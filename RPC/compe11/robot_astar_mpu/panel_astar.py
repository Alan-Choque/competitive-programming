"""Panel: foto de cuadricula -> OpenCV/HSV -> A* -> ESP32 GRID_PID_V4.

Ejemplos:
    python panel_astar.py
    python panel_astar.py --foto ejemplo_pista.jpg
    python panel_astar.py --analizar ejemplo_pista.jpg --orientacion norte

Para ejecutar la ruta REAL hay que conectar COM, pulsar ARMAR y EJECUTAR.
"""
from __future__ import annotations

import argparse
import json
import math
import os
from pathlib import Path
import queue
import threading
import time

import cv2
import numpy as np

from mapa_foto import (NOMBRES_DIRECCION, detectar_tablero,
                       dibujar_plan, ruta_a_movimientos, validar_mapa)
from enlace_robot import ErrorRuta, RobotEnlace, puertos_disponibles
from astar import astar


def cargar_imagen(path):
    archivo = np.fromfile(str(path), dtype=np.uint8)
    imagen = cv2.imdecode(archivo, cv2.IMREAD_COLOR)
    if imagen is None:
        raise ValueError('No se pudo abrir la foto: ' + str(path))
    return imagen


def guardar_imagen(path, imagen):
    sufijo = Path(path).suffix or '.png'
    resultado, bytes_ = cv2.imencode(sufijo, imagen)
    if not resultado:
        raise OSError('No se pudo convertir la imagen')
    bytes_.tofile(str(path))


def analizar_sin_ventana(ruta, filas=5, columnas=5, orientacion=0, salida=None):
    entrada = cargar_imagen(ruta)
    deteccion = detectar_tablero(entrada, filas, columnas)
    ruta_bfs = astar(deteccion.celdas)
    comandos = ruta_a_movimientos(ruta_bfs, orientacion)
    print('MATRIZ:', filas, 'filas x', columnas, 'columnas')
    for fila in deteccion.celdas:
        print(' '.join(fila))
    print('I=azul, M=rojo, #=negro, .=libre')
    print('Inicio (fila,columna):', tuple(n+1 for n in ruta_bfs[0]))
    print('Meta (fila,columna):', tuple(n+1 for n in ruta_bfs[-1]))
    print('Orientacion inicial:', NOMBRES_DIRECCION[orientacion])
    print('Distancia:', (len(ruta_bfs)-1)*30, 'cm')
    print('Ordenes:', ' ; '.join(m.comando for m in comandos))
    if salida:
        guardar_imagen(salida,dibujar_plan(deteccion.tablero,deteccion.celdas,ruta_bfs,ruta_bfs[0],orientacion))
        print('Vista del plan guardada en:', salida)
    return deteccion, comandos


class PanelMapa:
    def __init__(self, raiz, foto=None, camara=1, filas=5, columnas=5):
        import tkinter as tk
        from tkinter import ttk, filedialog, messagebox, scrolledtext
        from PIL import Image, ImageTk
        self.tk, self.ttk = tk, ttk
        self.filedialog, self.messagebox, self.scrolledtext = filedialog, messagebox, scrolledtext
        self.Image, self.ImageTk = Image, ImageTk
        self.raiz = raiz
        self.raiz.title('Robot A* · Foto -> Ruta -> ESP32 PID + MPU6050')
        self.raiz.geometry('1220x875')
        self.raiz.minsize(1020, 740)
        self.eventos = queue.Queue()
        self.enlace = None
        self.ejecutando = False
        self.cancelar_demo = threading.Event()
        self.foto_original = None
        self.foto_ruta = None
        self.deteccion = None
        self.matriz = None
        self.ruta = []
        self.ordenes = []
        self.pose = None
        self.orientacion_pose = 0
        self.imagen_tk = None
        self.ventana_camara = None
        self.cap = None
        self.valor_camara = tk.StringVar(value=str(camara))
        self.filas = tk.IntVar(value=filas)
        self.columnas = tk.IntVar(value=columnas)
        self.dir_inicial = tk.StringVar(value=NOMBRES_DIRECCION[0])
        self.puerto = tk.StringVar(value='COM7')
        self.pwm_izq = tk.IntVar(value=54)
        self.pwm_der = tk.IntVar(value=54)
        self.texto_manual = tk.StringVar(value='AVANZA 10')
        self.estado = tk.StringVar(value='Carga una foto o usa la cámara para obtener el mapa.')
        self.celda_clic = None

        base = ttk.Frame(raiz, padding=10)
        base.pack(fill='both', expand=True)
        izquierda = ttk.Frame(base)
        izquierda.pack(side='left', fill='both', expand=True)
        derecha = ttk.Frame(base, width=455)
        derecha.pack(side='right', fill='y', padx=(12,0))
        derecha.pack_propagate(False)
        ttk.Label(izquierda,text='Mapa rectificado · haz clic en una celda para corregirla',
                  font=('Segoe UI',12,'bold')).pack(anchor='w')
        self.canvas = tk.Canvas(izquierda, bg='#202733',highlightthickness=0,
                                width=650,height=650,cursor='hand2')
        self.canvas.pack(pady=(8,5),fill='both',expand=True)
        self.canvas.bind('<Button-1>',self.cambiar_celda)
        ttk.Label(izquierda,text='Clic: libre → obstáculo → inicio → meta → libre. '
                                      'Las celdas se numeran desde arriba y desde la izquierda.',
                  wraplength=650).pack(anchor='w')
        ttk.Label(izquierda,textvariable=self.estado,wraplength=650,
                  foreground='#1b65a9').pack(anchor='w',pady=(6,2))

        titulo = ttk.Label(derecha,text='1 · Fotografía y reconocimiento',font=('Segoe UI',12,'bold'))
        titulo.pack(anchor='w')
        foto_frame = ttk.Frame(derecha); foto_frame.pack(fill='x',pady=3)
        ttk.Button(foto_frame,text='Abrir foto...',command=self.abrir_foto).pack(side='left',expand=True,fill='x')
        ttk.Button(foto_frame,text='Marcar 4 esquinas',command=self.marcar_esquinas).pack(side='left',expand=True,fill='x',padx=4)
        ttk.Button(foto_frame,text='Guardar plan',command=self.guardar_plan).pack(side='left',expand=True,fill='x')
        cam_frame=ttk.Frame(derecha);cam_frame.pack(fill='x',pady=2)
        ttk.Label(cam_frame,text='Cámara (GlideX):').pack(side='left')
        ttk.Spinbox(cam_frame,from_=0,to=9,textvariable=self.valor_camara,width=5).pack(side='left',padx=6)
        ttk.Button(cam_frame,text='Abrir cámara / capturar',command=self.abrir_camara).pack(side='left',expand=True,fill='x')
        dim_frame = ttk.Frame(derecha); dim_frame.pack(fill='x',pady=(4,10))
        ttk.Label(dim_frame,text='Filas:').pack(side='left')
        ttk.Spinbox(dim_frame,from_=2,to=30,width=4,textvariable=self.filas).pack(side='left',padx=3)
        ttk.Label(dim_frame,text='Columnas:').pack(side='left',padx=(8,0))
        ttk.Spinbox(dim_frame,from_=2,to=30,width=4,textvariable=self.columnas).pack(side='left',padx=3)
        ttk.Button(dim_frame,text='Redetectar',command=self.detectar).pack(side='left',padx=(8,0))

        ttk.Label(derecha,text='2 · Orientación inicial y A*',font=('Segoe UI',12,'bold')).pack(anchor='w')
        orient_frame=ttk.Frame(derecha);orient_frame.pack(fill='x',pady=3)
        ttk.Label(orient_frame,text='El robot mira hacia:').pack(side='left')
        self.selector_direccion=ttk.Combobox(orient_frame,textvariable=self.dir_inicial,
            values=NOMBRES_DIRECCION,width=20,state='readonly')
        self.selector_direccion.pack(side='right',fill='x',expand=True,padx=(6,0))
        self.selector_direccion.bind('<<ComboboxSelected>>',lambda _e:self.planificar())
        ttk.Button(derecha,text='CALCULAR RUTA (A*)',command=self.planificar).pack(fill='x',pady=(2,5))
        self.ruta_txt=scrolledtext.ScrolledText(derecha,height=7,font=('Consolas',10),state='disabled',wrap='word')
        self.ruta_txt.pack(fill='x')

        ttk.Label(derecha,text='3 · ESP32 / MPU6050 / PWM base',font=('Segoe UI',12,'bold')).pack(anchor='w',pady=(10,2))
        conn=ttk.Frame(derecha);conn.pack(fill='x')
        self.combo_puerto=ttk.Combobox(conn,textvariable=self.puerto,width=15)
        self.combo_puerto.pack(side='left',fill='x',expand=True)
        ttk.Button(conn,text='Puertos',command=self.listar_puertos).pack(side='left',padx=3)
        ttk.Button(conn,text='Conectar',command=self.conectar).pack(side='left')
        ttk.Button(conn,text='Desconectar',command=self.desconectar).pack(side='left',padx=(3,0))
        pwm=ttk.Frame(derecha);pwm.pack(fill='x',pady=5)
        ttk.Label(pwm,text='PWM base izquierdo:').grid(row=0,column=0,sticky='w')
        tk.Scale(pwm,from_=40,to=85,variable=self.pwm_izq,orient='horizontal',length=195).grid(row=0,column=1)
        ttk.Label(pwm,text='PWM base derecho:').grid(row=1,column=0,sticky='w')
        tk.Scale(pwm,from_=40,to=85,variable=self.pwm_der,orient='horizontal',length=195).grid(row=1,column=1)
        ttk.Button(derecha,text='Aplicar PWM base (con robot detenido)',command=self.aplicar_pwm).pack(fill='x')
        ttk.Label(derecha,text='Son valores iniciales del PID, no PWM fijo. '
                              'Se restablecen a 54/54 si reinicias el ESP32.',
                  wraplength=440).pack(anchor='w')

        imu=ttk.Frame(derecha);imu.pack(fill='x',pady=(4,6))
        ttk.Button(imu,text='CALIMU · QUIETO',command=lambda:self.enviar_simple('CALIMU')).pack(side='left',fill='x',expand=True)
        ttk.Button(imu,text='Leer IMU',command=lambda:self.enviar_simple('IMU')).pack(side='left',fill='x',expand=True,padx=3)
        ttk.Button(imu,text='PARAM',command=lambda:self.enviar_simple('PARAM')).pack(side='left',fill='x',expand=True)
        ttk.Label(derecha,text='Antes de ARMAR: gira el robot a mano a la IZQUIERDA; IMU debe subir (+). Si baja, usa GIROSIGN -1; despues CALIMU quieto.',wraplength=440).pack(anchor='w')

        ttk.Label(derecha,text='4 · Pruebas de distancia, giro y ruta A*',font=('Segoe UI',12,'bold')).pack(anchor='w',pady=(10,2))
        fila_btn=ttk.Frame(derecha);fila_btn.pack(fill='x')
        ttk.Button(fila_btn,text='ARMAR',command=self.armar).pack(side='left',fill='x',expand=True)
        ttk.Button(fila_btn,text='EJECUTAR A*',command=self.ejecutar).pack(side='left',fill='x',expand=True,padx=4)
        ttk.Button(fila_btn,text='STOP',command=self.stop).pack(side='left',fill='x',expand=True)
        ttk.Button(derecha,text='Simular ruta (sin mover motores)',command=self.simular).pack(fill='x',pady=(4,1))
        man=ttk.Frame(derecha);man.pack(fill='x',pady=3)
        ttk.Entry(man,textvariable=self.texto_manual).pack(side='left',fill='x',expand=True)
        ttk.Button(man,text='Enviar comando',command=self.manual).pack(side='left',padx=(5,0))

        pruebas=ttk.Frame(derecha);pruebas.pack(fill='x',pady=(4,4))
        ttk.Button(pruebas,text='AVANZA 10',command=lambda:self.enviar_simple('AVANZA 10')).pack(side='left',fill='x',expand=True)
        ttk.Button(pruebas,text='AVANZA 100',command=lambda:self.enviar_simple('AVANZA 100')).pack(side='left',fill='x',expand=True,padx=3)
        ttk.Button(pruebas,text='GIRA +90',command=lambda:self.enviar_simple('GIRA 90')).pack(side='left',fill='x',expand=True,padx=3)
        ttk.Button(pruebas,text='GIRA -90',command=lambda:self.enviar_simple('GIRA -90')).pack(side='left',fill='x',expand=True)

        ttk.Label(derecha,text='Mensajes ESP32 / progreso',font=('Segoe UI',11,'bold')).pack(anchor='w',pady=(10,3))
        self.log=scrolledtext.ScrolledText(derecha,height=10,font=('Consolas',9),state='disabled',wrap='word')
        self.log.pack(fill='both',expand=True)
        self.escribir_log('A*: ruta estatica. PRIMERO CALIMU quieto, verificar IMU, ARMAR, despues avanzar.')
        self.raiz.after(90,self.procesar_eventos)
        self.raiz.protocol('WM_DELETE_WINDOW',self.cerrar)
        if foto:
            self.cargar_foto(foto)

    def escribir_log(self,texto):
        self.log.configure(state='normal')
        self.log.insert('end',texto+'\n')
        self.log.see('end')
        self.log.configure(state='disabled')

    def actualizar_texto_ruta(self, texto):
        self.ruta_txt.configure(state='normal')
        self.ruta_txt.delete('1.0','end')
        self.ruta_txt.insert('1.0',texto)
        self.ruta_txt.configure(state='disabled')

    def abrir_foto(self):
        ruta = self.filedialog.askopenfilename(title='Selecciona una foto de la pista',
               filetypes=[('Imagenes','*.jpg *.jpeg *.png *.bmp *.webp'),('Todos','*.*')])
        if ruta:
            self.cargar_foto(ruta)

    def cargar_foto(self,ruta):
        if self.ejecutando:
            self.messagebox.showwarning('Ruta en curso','Detén la ruta antes de cargar otro mapa.')
            return
        try:
            foto = cargar_imagen(ruta)
        except Exception as exc:
            self.messagebox.showerror('Error de imagen',str(exc));return
        self.foto_ruta = str(ruta)
        self.foto_original = foto
        self.detectar()

    def detectar(self,esquinas=None):
        if self.ejecutando:
            self.messagebox.showwarning('Ruta en curso','Detén la ruta antes de analizar otra foto.')
            return
        if self.foto_original is None:
            self.messagebox.showinfo('Falta foto','Abre primero una fotografía o captura la cámara.')
            return
        try:
            n,m=int(self.filas.get()),int(self.columnas.get())
            det=detectar_tablero(self.foto_original,n,m,esquinas=esquinas)
        except Exception as exc:
            self.estado.set('Detección automática falló. Usa «Marcar 4 esquinas».')
            self.messagebox.showwarning('Necesita cuatro esquinas',str(exc))
            return
        self.deteccion=det
        self.matriz=[fila[:] for fila in det.celdas]
        self.ruta=[];self.ordenes=[];self.pose=None
        self.escribir_log('Foto detectada: '+str(n)+'x'+str(m)+'. '+
                          ' / '.join(''.join(f) for f in det.celdas))
        if det.advertencias:
            self.escribir_log('AVISO: '+'; '.join(det.advertencias[:4]))
        self.planificar()

    def redibujar(self):
        if self.matriz is None:
            return
        imagen=dibujar_plan(self.deteccion.tablero,self.matriz,self.ruta,
              self.pose,self.orientacion_pose,700)
        self.mapa_ancho,self.mapa_alto=imagen.shape[1],imagen.shape[0]
        im=self.Image.fromarray(cv2.cvtColor(imagen,cv2.COLOR_BGR2RGB))
        self.imagen_tk=self.ImageTk.PhotoImage(image=im)
        self.canvas.delete('all')
        self.canvas.config(width=self.mapa_ancho,height=self.mapa_alto)
        self.canvas.create_image(0,0,anchor='nw',image=self.imagen_tk)

    def cambiar_celda(self,event):
        if self.matriz is None or self.ejecutando:
            return
        r=int(event.y * len(self.matriz)/max(self.mapa_alto,1))
        c=int(event.x * len(self.matriz[0])/max(self.mapa_ancho,1))
        if not (0<=r<len(self.matriz) and 0<=c<len(self.matriz[0])):
            return
        siguiente={'.':'#','#':'I','I':'M','M':'.'}[self.matriz[r][c]]
        if siguiente in ('I','M'):
            for fila in self.matriz:
                for j in range(len(fila)):
                    if fila[j]==siguiente:
                        fila[j]='.'
        self.matriz[r][c]=siguiente
        self.ruta=[];self.ordenes=[]
        self.pose=None
        self.planificar()

    def orientacion(self):
        return NOMBRES_DIRECCION.index(self.dir_inicial.get())

    def planificar(self):
        if self.matriz is None:
            return
        if self.ejecutando:
            self.messagebox.showwarning('Ruta activa','STOP antes de cambiar el plan.')
            return
        try:
            ruta=astar(self.matriz)
            movimientos=ruta_a_movimientos(ruta,self.orientacion())
            self.ruta=ruta
            self.ordenes=movimientos
            self.pose=ruta[0]
            self.orientacion_pose=self.orientacion()
            texto='Inicio: fila %d, col %d\nMeta: fila %d, col %d\n' % (
                ruta[0][0]+1,ruta[0][1]+1,ruta[-1][0]+1,ruta[-1][1]+1)
            texto+='Longitud: %d celdas = %d cm\n\n' % (len(ruta)-1,30*(len(ruta)-1))
            texto+='\n'.join(f'{i}. {x.comando}' for i,x in enumerate(movimientos,1))
            self.actualizar_texto_ruta(texto)
            self.estado.set('Ruta A* encontrada. VERIFICA el mapa y orienta el robot como seleccionaste.')
        except Exception as exc:
            self.ruta=[];self.ordenes=[];self.pose=None
            self.actualizar_texto_ruta('Ruta no disponible: '+str(exc))
            self.estado.set('Corrige el inicio, la meta o los obstáculos antes de seguir.')
        self.redibujar()

    def guardar_plan(self):
        if not self.ruta:
            self.messagebox.showwarning('Sin ruta','Primero calcula una ruta válida.');return
        archivo=self.filedialog.asksaveasfilename(title='Guardar plan',defaultextension='.json',
                                    filetypes=[('JSON','*.json')])
        if not archivo:return
        try:
            data={'filas':len(self.matriz),'columnas':len(self.matriz[0]),'celda_cm':30,
                  'orientacion_inicio':self.dir_inicial.get(),'mapa':self.matriz,
                  'ruta_1based':[[r+1,c+1] for r,c in self.ruta],
                  'comandos':[m.comando for m in self.ordenes],
                  'nota':'Plan estimado con foto inicial, NO posicion en tiempo real.'}
            Path(archivo).write_text(json.dumps(data,ensure_ascii=False,indent=2),encoding='utf-8')
            guardar_imagen(str(Path(archivo).with_suffix('.png')),
                           dibujar_plan(self.deteccion.tablero,self.matriz,self.ruta,
                                        self.ruta[0],self.orientacion(),750))
            self.escribir_log('Plan guardado: '+archivo)
        except Exception as exc:
            self.messagebox.showerror('Error guardando',str(exc))

    def marcar_esquinas(self):
        if self.foto_original is None or self.ejecutando:
            return
        original=self.foto_original
        h,w=original.shape[:2]
        escala=min(900/w,690/h,1.0)
        vista=cv2.resize(original,(round(w*escala),round(h*escala)))
        ventana=self.tk.Toplevel(self.raiz)
        ventana.title('4 esquinas de cuadrícula · TL → TR → BR → BL')
        self.ttk.Label(ventana,text='Haz clic en los cuatro extremos de la CUADRÍCULA en este orden: arriba-izq, arriba-der, abajo-der, abajo-izq.').pack()
        foto_tk=self.ImageTk.PhotoImage(self.Image.fromarray(cv2.cvtColor(vista,cv2.COLOR_BGR2RGB)))
        lienzo=self.tk.Canvas(ventana,width=vista.shape[1],height=vista.shape[0])
        lienzo.pack()
        lienzo.create_image(0,0,anchor='nw',image=foto_tk)
        lienzo.foto_tk=foto_tk
        puntos=[]
        def marcar(event):
            x=max(0,min(event.x,vista.shape[1]-1))
            y=max(0,min(event.y,vista.shape[0]-1))
            puntos.append((x/escala,y/escala))
            lienzo.create_oval(x-6,y-6,x+6,y+6,fill='#00efb7',outline='black')
            lienzo.create_text(x+12,y+12,text=str(len(puntos)),fill='#eeff00',font=('Segoe UI',13,'bold'))
            if len(puntos)==4:
                ventana.destroy()
                self.detectar(puntos)
        lienzo.bind('<Button-1>',marcar)

    def abrir_camara(self):
        if self.ventana_camara is not None:return
        try:
            indice=int(self.valor_camara.get())
            if not (0<=indice<=9):raise ValueError
        except ValueError:
            self.messagebox.showerror('Cámara','Indice de cámara 0..9.');return
        cap=cv2.VideoCapture(indice,cv2.CAP_DSHOW) if os.name=='nt' else cv2.VideoCapture(indice)
        if not cap.isOpened() and os.name=='nt':
            cap.release();cap=cv2.VideoCapture(indice)
        if not cap.isOpened():
            cap.release();self.messagebox.showerror('Cámara','No pude abrir la cámara '+str(indice)+'. Revisa GlideX/Shared Cam.')
            return
        self.cap=cap
        ventana=self.tk.Toplevel(self.raiz);ventana.title('Cámara · captura vista completa desde arriba')
        self.ventana_camara=ventana
        foto=self.ttk.Label(ventana);foto.pack(padx=8,pady=8)
        self._foto_video=foto
        self._ultimo_frame=None
        barra=self.ttk.Frame(ventana);barra.pack(fill='x',padx=8,pady=(0,8))
        self.ttk.Button(barra,text='Capturar foto',command=self.capturar_camara).pack(side='left',fill='x',expand=True)
        self.ttk.Button(barra,text='Cerrar',command=self.cerrar_camara).pack(side='left',fill='x',expand=True)
        ventana.protocol('WM_DELETE_WINDOW',self.cerrar_camara)
        self.actualizar_camara()

    def actualizar_camara(self):
        if self.cap is None or self.ventana_camara is None:return
        ok,frame=self.cap.read()
        if ok and frame is not None:
            self._ultimo_frame=frame
            h,w=frame.shape[:2]
            escala=min(820/max(w,1),600/max(h,1),1.0)
            muestra=cv2.resize(frame,(round(w*escala),round(h*escala)))
            imagen=self.ImageTk.PhotoImage(self.Image.fromarray(cv2.cvtColor(muestra,cv2.COLOR_BGR2RGB)))
            self._foto_video.configure(image=imagen)
            self._foto_video.image=imagen
        self.raiz.after(85,self.actualizar_camara)

    def capturar_camara(self):
        if self._ultimo_frame is None:return
        self.foto_original=self._ultimo_frame.copy()
        self.foto_ruta='Captura de cámara'
        self.cerrar_camara()
        self.detectar()

    def cerrar_camara(self):
        if self.cap is not None:self.cap.release()
        self.cap=None
        if self.ventana_camara is not None:
            self.ventana_camara.destroy()
        self.ventana_camara=None

    def listar_puertos(self):
        opciones=puertos_disponibles()
        if not opciones:
            self.messagebox.showinfo('Puertos','No encuentro puertos. ¿Está emparejado el Bluetooth SPP?')
            return
        self.combo_puerto.configure(values=[x.split(' — ')[0] for x in opciones])
        self.escribir_log('Puertos: '+' | '.join(opciones))

    def conectar(self):
        if self.enlace and self.enlace.activo.is_set():
            self.escribir_log('Ya existe una conexión activa.');return
        puerto=self.puerto.get().strip()
        if not puerto:
            self.messagebox.showwarning('Puerto','Selecciona el puerto serie.');return
        self.estado.set('Abriendo '+puerto+' ...')
        def abrir():
            try:
                robot=RobotEnlace(puerto,self.eventos)
                self.eventos.put(('conectado',robot))
            except Exception as exc:
                self.eventos.put(('conexion_fallida',str(exc)))
        threading.Thread(target=abrir,daemon=True).start()

    def desconectar(self):
        if self.ejecutando:self.stop()
        if self.enlace:
            self.enlace.cerrar();self.enlace=None
        self.escribir_log('Desconectado. Motor detenido.')

    def aplicar_pwm(self):
        if self.ejecutando:
            self.messagebox.showwarning('Moviendo','PWM solo se cambia con el robot detenido.');return
        if not self.enlace:
            self.messagebox.showinfo('Conexión','Conecta primero el ESP32 con firmware ASTAR_MPU_V1.');return
        if self.enlace.ocupado:
            self.messagebox.showwarning('Robot moviendo','Detén o termina el movimiento antes de cambiar el PWM.');return
        try:
            self.enlace.pwm_base(self.pwm_izq.get(),self.pwm_der.get())
        except Exception as exc:
            self.messagebox.showerror('PWM',str(exc))

    def armar(self):
        if not self.enlace:
            self.messagebox.showinfo('Sin conexión','Conecta el ESP32.');return
        if self.ejecutando:return
        try:
            self.enlace.armar()
            self.estado.set('Esperando confirmación ARMADO del ESP32...')
        except Exception as exc:
            self.messagebox.showerror('ARMAR',str(exc))

    def enviar_simple(self, texto):
        if not self.enlace or not self.enlace.activo.is_set():
            self.messagebox.showwarning('Sin conexion','Conecta el ESP32 primero.');return
        if self.ejecutando:
            self.messagebox.showwarning('Ruta activa','STOP antes de enviar orden manual.');return
        texto=texto.strip().upper()
        if texto == 'STOP':self.stop();return
        if texto == 'ARMAR':self.armar();return
        if texto.startswith(('AVANZA ','ATRAS ','GIRA ')):
            if self.enlace.ocupado:
                self.messagebox.showwarning('Robot ocupado','Espera FIN antes de otra orden.');return
            if not self.enlace.armado:
                self.messagebox.showwarning('No ARMADO','CALIMU quieto, IMU y ARMAR. Espera confirmacion ARMADO.');return
            self.ejecutando=True
            robot=self.enlace
            def trabajo():
                try:
                    parte=texto.split()
                    valor=float(parte[1])
                    if parte[0]=='GIRA':timeout=15+25*math.ceil(abs(valor)/90)
                    else:timeout=15+18*math.ceil(abs(valor)/30)
                    respuesta=robot.ejecutar_uno(texto,timeout)
                    self.eventos.put(('manual_fin',respuesta))
                except Exception as exc:
                    self.eventos.put(('ruta_fallida','Movimiento manual: '+str(exc)))
            threading.Thread(target=trabajo,daemon=True).start()
        else:
            if self.enlace.ocupado:
                self.messagebox.showwarning('Ocupado','Espera al final del movimiento.');return
            try:
                self.enlace.enviar(texto)
                self.escribir_log('PC → ESP32: '+texto)
            except Exception as exc:self.messagebox.showerror('Comando',str(exc))

    def manual(self):
        orden=self.texto_manual.get().strip().upper()
        permitidos={'PARAM','IMU','CALIMU','ENC','HOLA','ARMAR','STOP'}
        if orden not in permitidos and not orden.startswith(('GIROSIGN ','PWMBASE ','GIRA ','AVANZA ','ATRAS ')):
            self.messagebox.showwarning('Comando','Usa CALIMU, IMU, ARMAR, AVANZA 100, GIRA 90, GIRA -90, GIROSIGN -1, STOP.');return
        self.enviar_simple(orden)

    def stop(self):
        self.cancelar_demo.set()
        if self.enlace:self.enlace.detener()
        self.estado.set('STOP: ruta cancelada. Vuelve a ARMAR antes de iniciar otra ruta.')
        self.escribir_log('STOP enviado / cancelación solicitada.')

    def ejecutar(self):
        if self.ejecutando:
            self.messagebox.showwarning('Ruta activa','Ya se está ejecutando.');return
        if not self.ruta:
            self.messagebox.showwarning('Sin ruta','Corrige la imagen y calcula A* primero.');return
        if not self.enlace or not self.enlace.activo.is_set():
            self.messagebox.showwarning('Sin robot','Conecta ESP32 y ejecuta CALIMU. Puedes usar SIMULAR.');return
        if not self.enlace.armado:
            self.messagebox.showwarning('No armado','CALIMU quieto, revisa IMU y pulsa ARMAR.');return
        if self.enlace.ocupado:
            self.messagebox.showwarning('Robot moviendo','Espera FIN del movimiento manual antes de ejecutar A*.');return
        info=f'Verifica lo siguiente:\n\n1. El robot está CENTRADO en la celda azul.\n2. Mira hacia {self.dir_inicial.get()} respecto de la FOTO.\n3. La pista está libre salvo los obstáculos marcados.\n4. Tienes STOP y corte físico de energía accesibles.\n\nNO hay localización real ni detección de choques. ¿Ejecutar?'
        if not self.messagebox.askyesno('Confirmar ruta real',info):return
        self.ejecutando=True
        self.cancelar_demo.clear()
        self.pose=self.ruta[0]
        self.orientacion_pose=self.orientacion()
        plan=self.ordenes[:]
        robot=self.enlace
        def correr():
            try:
                for i,paso in enumerate(plan,1):
                    if self.cancelar_demo.is_set():raise ErrorRuta('Cancelado')
                    self.eventos.put(('paso_inicio',(i,len(plan),paso.comando)))
                    # Timeout conservador: una orden de 300 cm tiene 10 tramos PID.
                    n=max(1,math.ceil(paso.celdas_avanzadas))
                    if paso.comando.startswith('GIRA'):
                        n=max(1,math.ceil(abs(float(paso.comando.split()[1]))/90))
                    timeout=15+25*n
                    robot.ejecutar_uno(paso.comando,timeout)
                    self.eventos.put(('paso_fin',paso))
                self.eventos.put(('ruta_terminada','Ruta completa; posición mostrada es estimada.'))
            except Exception as exc:
                self.eventos.put(('ruta_fallida',str(exc)))
        threading.Thread(target=correr,daemon=True).start()

    def simular(self):
        if self.ejecutando:return
        if not self.ruta:
            self.messagebox.showwarning('Sin ruta','Primero calcula A*.');return
        self.ejecutando=True;self.cancelar_demo.clear()
        self.pose=self.ruta[0];self.orientacion_pose=self.orientacion()
        plan=self.ordenes[:]
        def hacer():
            for i,paso in enumerate(plan,1):
                if self.cancelar_demo.is_set():
                    self.eventos.put(('ruta_fallida','Simulación cancelada.'));return
                self.eventos.put(('paso_inicio',(i,len(plan),paso.comando+' (simulado)')))
                time.sleep(.5)
                if self.cancelar_demo.is_set():
                    self.eventos.put(('ruta_fallida','Simulación cancelada.'));return
                self.eventos.put(('paso_fin',paso))
            self.eventos.put(('ruta_terminada','Simulación terminada. NINGÚN MOTOR se movió.'))
        threading.Thread(target=hacer,daemon=True).start()

    def procesar_eventos(self):
        procesados=0
        while procesados<70:
            try:tipo,valor=self.eventos.get_nowait()
            except queue.Empty:break
            procesados+=1
            if tipo=='mensaje':
                self.escribir_log('ESP32: '+valor)
                if valor=='ARMADO':self.estado.set('ESP32 ARMADO. Listo para EJECUTAR RUTA.')
                if valor.startswith('PWMBASE OK'):self.estado.set('PWM base ajustado: '+valor)
                if valor.startswith('CALIMU OK'):
                    self.estado.set('MPU6050 CALIBRADO. Comprueba IMU girando a mano; despues ARMAR.')
                if valor.startswith('ERROR'):
                    self.estado.set('ESP32: '+valor)
            elif tipo=='telemetria':
                # Mostrar una parte de la telemetria, sin saturar el log.
                if 'YAW=' in valor:
                    self.estado.set(valor[:170])
            elif tipo=='error':
                self.escribir_log('ERROR: '+valor)
                self.estado.set('CONEXIÓN PERDIDA. No ejecutar.')
            elif tipo=='conectado':
                self.enlace=valor
                self.escribir_log('Conectado a '+valor.puerto+'; CALIMU e IMU antes de ARMAR.')
                self.estado.set('Conectado. CALIMU quieto, comprueba IMU (+ izquierda), luego ARMAR.')
            elif tipo=='conexion_fallida':
                self.escribir_log('No se pudo conectar: '+valor)
                self.messagebox.showerror('Conexión',valor)
            elif tipo=='manual_fin':
                self.ejecutando=False
                self.estado.set('FIN manual: '+valor)
                self.escribir_log('FIN manual: '+valor)
            elif tipo=='paso_inicio':
                idx,n,cmd=valor
                self.estado.set('EJECUTANDO '+str(idx)+'/'+str(n)+': '+cmd)
                self.escribir_log('Paso '+str(idx)+'/'+str(n)+': '+cmd)
            elif tipo=='paso_fin':
                self.pose=valor.posicion
                self.orientacion_pose=valor.orientacion
                self.redibujar()
                self.escribir_log('FIN: '+valor.comando+' -> posición ESTIMADA '+str(tuple(v+1 for v in valor.posicion)))
            elif tipo=='ruta_terminada':
                self.ejecutando=False
                self.estado.set(valor)
                self.escribir_log(valor)
            elif tipo=='ruta_fallida':
                self.ejecutando=False
                self.estado.set('RUTA DETENIDA / ERROR: '+valor)
                self.escribir_log('RUTA DETENIDA / ERROR: '+valor)
                if self.enlace and self.enlace.activo.is_set():
                    self.enlace.detener()
        self.raiz.after(90,self.procesar_eventos)

    def cerrar(self):
        self.cancelar_demo.set()
        self.cerrar_camara()
        if self.enlace:self.enlace.cerrar();self.enlace=None
        self.raiz.destroy()


def main():
    ap=argparse.ArgumentParser(description='Foto de pista -> A* -> ESP32 por celdas.')
    ap.add_argument('--foto',help='Foto inicial para el panel.')
    ap.add_argument('--camara',type=int,default=1,help='Indice de cámara (GlideX).')
    ap.add_argument('--filas',type=int,default=5)
    ap.add_argument('--columnas',type=int,default=5)
    ap.add_argument('--analizar',help='Solo analiza foto, sin ventana ni robot.')
    ap.add_argument('--orientacion',choices=['norte','este','sur','oeste'],default='norte')
    ap.add_argument('--salida',help='PNG de la ruta al usar --analizar.')
    args=ap.parse_args()
    if args.analizar:
        analizar_sin_ventana(args.analizar,args.filas,args.columnas,
                            ['norte','este','sur','oeste'].index(args.orientacion),args.salida)
        return
    import tkinter as tk
    root=tk.Tk()
    PanelMapa(root,args.foto,args.camara,args.filas,args.columnas)
    root.mainloop()


if __name__=='__main__':
    main()
