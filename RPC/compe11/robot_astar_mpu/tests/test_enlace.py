import queue
import sys
import threading
import time
import types
import unittest
from pathlib import Path
from unittest.mock import patch
sys.path.insert(0, str(Path(__file__).resolve().parents[1]))
import enlace_robot

class SerialFalso:
    def __init__(self, puerto, baudrate, timeout, write_timeout):
        self.puerto=puerto
        self.buffer=queue.Queue()
        self.sent=[]
        self.closed=False
        self.terminar_imediatamente=True
        self.firmware='LISTO ASTAR_MPU_V1 SUMO_ESP32'
    def write(self, data):
        c=data.decode('ascii').strip()
        self.sent.append(c)
        if c=='HOLA': self.buffer.put(self.firmware)
        if c=='PARAM': self.buffer.put('PARAM CPR=1369.6/1370.4 IMU=SIN_CAL')
        if c=='CALIMU':self.buffer.put('CALIMU OK OFFSET=0.12 SD=0.01 YAW=0.0 SIGN=1')
        if c=='ARMAR':self.buffer.put('ARMADO')
        if c.startswith(('AVANZA','GIRA','ATRAS')):
            self.buffer.put('RUTA INICIO '+c)
            if self.terminar_imediatamente:self.buffer.put('FIN '+c)
        if c=='STOP':self.buffer.put('STOPPED')
        return len(data)
    def flush(self):pass
    def close(self):self.closed=True
    def readline(self):
        try: return (self.buffer.get(timeout=.015)+'\n').encode()
        except queue.Empty:return b''

class PruebasComunicacion(unittest.TestCase):
    def test_armar_fin_stop(self):
        fake=SerialFalso('COM_FAKE',115200,.16,.6)
        with patch.object(enlace_robot,'serial',types.SimpleNamespace(Serial=lambda *a,**kw:fake)):
            e=enlace_robot.RobotEnlace('COM_FAKE',queue.Queue())
            self.assertEqual(e.version,'ASTAR_MPU_V1')
            with self.assertRaisesRegex(enlace_robot.ErrorRuta,'CALIMU'):e.armar()
            e.enviar('CALIMU')
            for _ in range(70):
                if e.calibrado:break
                time.sleep(.015)
            self.assertTrue(e.calibrado)
            e.armar()
            for _ in range(70):
                if e.armado:break
                time.sleep(.015)
            self.assertTrue(e.armado)
            fin=e.ejecutar_uno('AVANZA 100',2)
            self.assertIn('FIN AVANZA 100',fin)
            e.detener()
            self.assertIn('STOP',fake.sent)
            e.cerrar()
            self.assertTrue(fake.closed)
    def test_firmware_incompatible(self):
        fake=SerialFalso('COM_FAKE',115200,.16,.6)
        fake.firmware='LISTO GRID_PID_V4 SUMO_ESP32'
        with patch.object(enlace_robot,'serial',types.SimpleNamespace(Serial=lambda *a,**kw:fake)):
            with self.assertRaisesRegex(enlace_robot.ErrorRuta,'incompatible'):
                enlace_robot.RobotEnlace('COM_FAKE',queue.Queue())

if __name__=='__main__':unittest.main()
