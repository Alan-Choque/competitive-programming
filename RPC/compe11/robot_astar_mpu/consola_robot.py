"""Consola sin OpenCV/Tk para calibrar MPU y probar movimientos PID del ESP32.
Uso: python consola_robot.py COM7
"""
from __future__ import annotations
import queue
import sys
import threading
import time
from enlace_robot import RobotEnlace, ErrorRuta

AYUDA = '''\nÓrdenes:
 CALIMU       (robot QUIETO 2,3 s)
 IMU          (ángulo YAW y velocidad angular)
 GIROSIGN -1  (solo si girar a la izquierda marca negativo; luego CALIMU)
 ARMAR        (esperar confirmación ARMADO)
 AVANZA 10 | AVANZA 100 | AVANZA X
 ATRAS 30
 GIRA 90 | GIRA -90 | GIRA 180
 PWMBASE 54 54 | PARAM | ENC
 STOP | SALIR
Al ejecutar un movimiento, Ctrl+C lo detiene.
'''

def main():
    if len(sys.argv)!=2:
        print('Uso: python consola_robot.py COM7');return 2
    eventos=queue.Queue()
    try: robot=RobotEnlace(sys.argv[1],eventos)
    except Exception as exc:
        print('Error de conexión:',exc);return 1
    print('Conectado; firmware:',robot.version)
    print(AYUDA)
    try:
        while True:
            try:
                while True:
                    tipo,valor=eventos.get_nowait()
                    if tipo!='telemetria':print('ESP32:',valor)
            except queue.Empty:pass
            try: cmd=input('robot> ').strip().upper()
            except EOFError:break
            if not cmd:continue
            if cmd=='SALIR':break
            if cmd=='AYUDA':print(AYUDA);continue
            if cmd=='STOP':robot.detener();print('STOP enviado; no está armado.');continue
            if cmd=='ARMAR':
                try:robot.armar()
                except Exception as exc:print('Error:',exc)
                else:
                    for _ in range(40):
                        if robot.armado:break
                        time.sleep(.05)
                    print('ARMADO confirmado' if robot.armado else 'Sin confirmación ARMADO; revisa respuestas del ESP32.')
                continue
            if cmd.startswith(('AVANZA ','ATRAS ','GIRA ')):
                try:
                    cantidad=float(cmd.split()[1])
                    pasos=int((abs(cantidad)+(89 if cmd.startswith('GIRA') else 29))//(90 if cmd.startswith('GIRA') else 30))
                    resultado=robot.ejecutar_uno(cmd,15+25*max(1,pasos))
                    print('ESP32:',resultado)
                except KeyboardInterrupt:
                    robot.detener();print('\nSTOP enviado al robot.')
                except Exception as exc:print('Error:',exc)
                continue
            if cmd=='CALIMU' or cmd in ('IMU','ENC','PARAM','HOLA') or cmd.startswith(('GIROSIGN ','PWMBASE ')):
                try:robot.enviar(cmd)
                except Exception as exc:print('Error:',exc)
                # Capturar y mostrar respuesta de manera cómoda, sin bloquear el enlace
                time.sleep(2.7 if cmd=='CALIMU' else .2)
                while not eventos.empty():
                    tipo,valor=eventos.get_nowait()
                    if tipo!='telemetria':print('ESP32:',valor)
            else:print('Orden no reconocida. Escribe AYUDA.')
    except KeyboardInterrupt:
        print('\nSTOP enviado.');robot.detener()
    finally:
        robot.cerrar()
    return 0

if __name__=='__main__':sys.exit(main())
