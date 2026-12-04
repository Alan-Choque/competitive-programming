"""Enlace serie exclusivo para ASTAR_MPU_V1. Python calcula A*; ESP32 controla PID + MPU6050."""
from __future__ import annotations

import math
import queue
import threading
import time

try:
    import serial
    from serial.tools import list_ports
except ImportError:
    serial = None
    list_ports = None


def puertos_disponibles():
    if list_ports is None:
        return []
    return [f'{p.device} — {p.description}' for p in list_ports.comports()]


class ErrorRuta(RuntimeError):
    pass


class RobotEnlace:
    def __init__(self, puerto: str, eventos: queue.Queue):
        if serial is None:
            raise RuntimeError('Instala pyserial: python -m pip install pyserial')
        self.eventos = eventos
        self.puerto = puerto
        self.serial = serial.Serial(puerto, baudrate=115200, timeout=.16, write_timeout=.6)
        self.candado = threading.RLock()
        self.condicion = threading.Condition()
        self.activo = threading.Event()
        self.activo.set()
        self.cancelado = threading.Event()
        self.armado = False
        self.ocupado = False
        self.version = ''
        self.calibrado = False
        self.version_recibida = threading.Event()
        self.n_terminal = 0
        self.ultima_terminal = ''
        # Abrir el COM USB normalmente reinicia el ESP32.
        time.sleep(2.0)
        self.hilo_lector = threading.Thread(target=self._lector, daemon=True)
        self.hilo_latido = threading.Thread(target=self._latido, daemon=True)
        self.hilo_lector.start()
        self.hilo_latido.start()
        self.enviar('HOLA')
        if not self.version_recibida.wait(5):
            self.cerrar()
            raise ErrorRuta('Sin respuesta compatible al comando HOLA. Revisa COM y firmware ASTAR_MPU_V1.')
        if self.version != 'ASTAR_MPU_V1':
            version=self.version
            self.cerrar()
            raise ErrorRuta('Firmware incompatible: '+version+'. Carga robot_astar_mpu.ino.')
        self.enviar('PARAM')

    def _evento(self, nombre, mensaje):
        self.eventos.put((nombre, mensaje))

    def enviar(self, orden: str):
        if not self.activo.is_set():
            raise ErrorRuta('Puerto cerrado o enlace perdido.')
        with self.candado:
            self.serial.write((orden.strip() + '\n').encode('ascii'))
            self.serial.flush()

    def _latido(self):
        while self.activo.is_set():
            try:
                self.enviar('HB')
            except Exception as exc:
                if self.activo.is_set():
                    self._fallo(str(exc))
                return
            time.sleep(.25)

    def _fallo(self, mensaje):
        if not self.activo.is_set():
            return
        self.cancelado.set()
        self.activo.clear()
        self.version_recibida.set()
        self.armado = False
        self.ocupado = False
        self._evento('error', 'Comunicación interrumpida: ' + mensaje)
        with self.condicion:
            self.n_terminal += 1
            self.ultima_terminal = 'ERROR ENLACE'
            self.condicion.notify_all()

    def _lector(self):
        while self.activo.is_set():
            try:
                linea = self.serial.readline().decode('utf-8', errors='replace').strip()
            except Exception as exc:
                if self.activo.is_set():
                    self._fallo(str(exc))
                break
            if not linea:
                continue
            if linea.startswith('PID '):
                # No inundar la interfaz: las mediciones llegan a 4 Hz.
                self._evento('telemetria', linea)
            else:
                self._evento('mensaje', linea)
            if linea.startswith(('RUTA INICIO ', 'INICIO PID:')):
                self.ocupado = True
            elif linea.startswith(('FIN ', 'STOPPED', 'ERROR')):
                self.ocupado = False
            if linea.startswith('LISTO ASTAR_MPU_V1'):
                self.version = 'ASTAR_MPU_V1'
                self.version_recibida.set()
            elif linea.startswith('LISTO GRID_PID_'):
                self.version = 'GRID_PID_ANTIGUO'
                self.version_recibida.set()
            elif linea.startswith('ERROR HARDWARE'):
                self.version = 'ERROR_HARDWARE'
                self.version_recibida.set()
            if linea.startswith('CALIMU OK'):
                self.calibrado = True
            if linea.startswith('GIROSIGN OK') or linea.startswith('ERROR IMU'):
                self.calibrado = False
            elif linea == 'ARMADO':
                self.armado = True
            elif linea.startswith(('ERROR', 'STOPPED')):
                self.armado = False
            if linea.startswith(('FIN ', 'ERROR', 'STOPPED')):
                with self.condicion:
                    self.n_terminal += 1
                    self.ultima_terminal = linea
                    self.condicion.notify_all()

    def armar(self):
        if self.version != 'ASTAR_MPU_V1':
            raise ErrorRuta('Firmware no compatible con MPU6050')
        if not self.calibrado:
            raise ErrorRuta('Primero pulsa CALIMU con robot QUIETO y espera CALIMU OK.')
        self.cancelado.clear()
        self.enviar('ARMAR')

    def detener(self):
        self.cancelado.set()
        self.armado = False
        self.ocupado = False
        try:
            self.enviar('STOP')
        except Exception:
            pass
        with self.condicion:
            self.condicion.notify_all()

    def pwm_base(self, izquierdo: float, derecho: float):
        if not (math.isfinite(izquierdo) and math.isfinite(derecho) and
                40 <= izquierdo <= 85 and 40 <= derecho <= 85):
            raise ValueError('PWM base izquierdo y derecho deben estar entre 40 y 85.')
        self.enviar(f'PWMBASE {izquierdo:.1f} {derecho:.1f}')

    def ejecutar_uno(self, comando: str, tiempo_max: float):
        """Enviar movimiento y esperar FIN. STOP interrumpe la espera de inmediato."""
        if not self.armado:
            raise ErrorRuta('El ESP32 no esta ARMADO. Pulsa ARMAR y espera confirmacion.')
        if self.cancelado.is_set():
            raise ErrorRuta('Ruta cancelada.')
        with self.condicion:
            anterior = self.n_terminal
        # La orden va completa: nunca mandar otro paso hasta FIN.
        self.enviar(comando)
        limite = time.monotonic() + tiempo_max
        with self.condicion:
            while True:
                if self.cancelado.is_set():
                    raise ErrorRuta('Ruta detenida por el operador.')
                if not self.activo.is_set():
                    raise ErrorRuta('Se perdió la conexión con el ESP32.')
                if self.n_terminal > anterior:
                    final = self.ultima_terminal
                    if final.startswith('FIN '):
                        return final
                    raise ErrorRuta('ESP32 respondió: ' + final)
                espera = limite - time.monotonic()
                if espera <= 0:
                    self.detener()
                    raise ErrorRuta('Tiempo máximo sin FIN para ' + comando)
                self.condicion.wait(min(.25, espera))

    def cerrar(self):
        if not self.activo.is_set():
            try:
                self.serial.close()
            except Exception:
                pass
            return
        self.detener()
        time.sleep(.07)
        self.activo.clear()
        try:
            self.serial.close()
        except Exception:
            pass
