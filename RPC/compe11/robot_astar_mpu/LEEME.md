# Navegación A* + ESP32 PID + MPU6050 (SEPARADO de las figuras)

**Este proyecto no contiene ni importa el reconocedor de triángulos/flechas ni su panel.** Es otro programa. Foto de pista → OpenCV → A* → secuencia de movimientos → ESP32 con PID de ruedas y corrección del ángulo mediante MPU6050.

## Archivos

- `robot_astar_mpu/robot_astar_mpu.ino`: firmware NUEVO para el ESP32 clásico. Reemplaza temporalmente el V4 cargado. No necesita bibliotecas Arduino externas (usa `Wire`, `BluetoothSerial`, `Preferences` y `driver/pulse_cnt.h` del paquete Espressif 3.x).
- `panel_astar.py`: **único programa a ejecutar en la PC**.
- `astar.py`: A* Manhattan, 4 vecinos, costes unitarios. No utiliza BFS para planificar.
- `mapa_foto.py`: detección de cuadrícula/perspectiva, azul-inicio, rojo-meta y negro-obstáculos mediante OpenCV HSV. Incluye métodos auxiliares heredados, sin reconocimiento de figuras.
- `enlace_robot.py`: Bluetooth/USB (solo firmware `ASTAR_MPU_V1`, confirma ARMADO y FIN, envía heartbeat y STOP).
- `ejemplo_pista.jpg`, `ruta_astar.png`: foto de ejemplo y plan calculado.

## Conexiones (NO cambies los cables de los motores)

| Función | GPIO |
|---|---|
| AIN1 / AIN2 / PWMA izquierda | 25 / 26 / 27 |
| BIN1 / BIN2 / PWMB derecha | 32 / 33 / 14 |
| STBY | 13 |
| Encoder IZQ H1/H2 | 34 / 35 |
| Encoder DER H1/H2 | 16 / 17 |
| MPU6050 SDA | 21 |
| MPU6050 SCL | 22 |
| MPU6050 VCC | 3V3, solo si el módulo lo admite |
| MPU6050 GND | GND común |

**GPIO 21 = el pin P21 de tu placa de expansión**; comprueba el GPIO22 en su serigrafía, no asumas que `R22` significa GPIO22 sin verificarlo. Para pruebas con el sensor: MPU6050/ GY-521, dirección `0x68` o `0x69`. El sensor debe estar firmemente sujeto, horizontal, con su eje Z vertical. **No pases 5 V a GPIO21/22 ni a entradas de encoder.**

**Datos iniciales**: CPR izquierdo 1369.6, derecho 1370.4 (medidos), rueda ~3 cm y vía centro-centro ~14 cm (aproximados). `SIGNO_MOTOR_L=1`, `SIGNO_MOTOR_R=-1` en las conexiones ORIGINALES. `SIGNO_ENCODER_L=1`, `SIGNO_ENCODER_R=-1`. `PWMB` y los signos necesitan revisarse si aún tienes motores intercambiados.

## Arduino

1. Con la batería de motores apagada, abre `robot_astar_mpu/robot_astar_mpu.ino` en Arduino IDE. Selecciona placa **ESP32 Dev Module (ESP32 clásico)** y paquete Espressif Arduino-ESP32 3.x.
2. Carga el firmware por USB. Cierra Monitor Serie si vas a usar ese mismo puerto desde Python. No uses simultáneamente otro panel.
3. Abre Python, conecta el puerto COM Bluetooth saliente de `SUMO_ESP32` o USB. El programa exige respuesta `LISTO ASTAR_MPU_V1` y rechaza firmware viejo.

## Python (Windows)

En la carpeta donde estén `panel_astar.py`, `astar.py`, `mapa_foto.py`, `enlace_robot.py`:

```powershell
py -m pip install -r requirements.txt
py panel_astar.py --foto ejemplo_pista.jpg
```

Para GlideX usa `--camara 1` (o `0`/`2` según Windows). En el panel pulsa **Abrir cámara / capturar** para tomar una foto DESDE ARRIBA de toda la pista. Si el borde negro no se reconoce, usa **Marcar 4 esquinas**. Revisa y corrige cualquier celda con clics. Selecciona la orientación física del robot antes de A*.

### PRIMERO: calibrar el MPU6050 sobre el suelo

1. Coloca el robot sobre una superficie firme y plana, SIN moverlo, SIN órdenes de motor y con un interruptor de corte accesible.
2. Conecta el ESP32 y pulsa **CALIMU · QUIETO**; se toman lecturas durante ~2,3 segundos. Espera `CALIMU OK OFFSET=... SD=...`.
3. Pulsa **Leer IMU**: `YAW` estará cerca de 0°. Con el robot todavía apagado/desarmado, **gira TODO el robot manualmente unos 90° hacia la izquierda**, sin forzar ruedas individualmente. Lee `IMU` de nuevo. El valor debe aumentar hacia **+90°**. Si desciende a -90°, envía `GIROSIGN -1` o `GIROSIGN 1` según el valor mostrado en `PARAM`, y vuelve a `CALIMU` quieto. Solo cambia el signo si hace falta.
4. Coloca el robot de nuevo mirando hacia la orientación que elijas en el panel; recalibra `CALIMU` para poner `YAW=0°` cuando esté perfectamente quieto. Pulsa **ARMAR**, espera `ARMADO`.

No se calibra automáticamente al tocar el suelo ni mientras mueve las ruedas: **se calibra quieto al inicio de cada encendido y cuando el ángulo empieza a derivar**. El MPU6050 Z integrado puede tener deriva: no garantiza navegación perfecta indefinida.

### Pruebas MANUALES con PID y gyro

Usa botones **AVANZA 10**, **AVANZA 100**, **GIRA +90**, **GIRA -90** o introduce comandos en el campo de texto:

```text
AVANZA 10
AVANZA 100
AVANZA 60
ATRAS 30
GIRA 90
GIRA -90
IMU
ENC
PARAM
PWMBASE 54 54
STOP
```

**AVANZA 100** = 30 + 30 + 30 + 10 cm con pausas de 650 ms. Cada tramo mantiene como referencia el ángulo de inicio de la recta. **GIRA 180** = dos giros de 90°, pero ahora controlados por el ángulo leído del MPU6050. `GIRA +90` es izquierda; `GIRA -90` es derecha si el signo del gyro fue verificado. Tras cualquier error o STOP, vuelve a ARMAR. STOP por software **no sustituye** al corte físico de energía.

**Ajustes de PWM**: el control `PWMBASE` modifica la compensación inicial de cada PID entre 40 y 85; no es PWM fijo y no cambia GPIO. Empieza en 54/54 y deja el resto de las ganancias intactas hasta medir.

### A* con foto

1. Captura o sube la foto de la pista completa. La cuadrícula debe quedar rectificada y mostrar solo un azul (`I`), un rojo (`M`) y negros (`#`). Haz clic sobre las celdas si están mal.
2. Selecciona **Norte/Este/Sur/Oeste** según la dirección en que esté mirando el frente del robot respecto de la FOTO, no del norte geográfico.
3. Pulsa **CALCULAR RUTA (A*)**. Usa **Simular** antes de cualquier movimiento real.
4. Coloca el **centro de las ruedas del robot en el centro de la celda azul**. Recalibra quieto, pulsa ARMAR y EJECUTAR A*.
5. Python espera `FIN` de cada orden antes de enviar la siguiente. La posición dibujada es la prevista, NO la medida por cámara.

Con `ejemplo_pista.jpg`, 5x5, orientación norte: `AVANZA 90`, `GIRA -90`, `AVANZA 120`, longitud 7 celdas = 210 cm. Cada avance se divide internamente en celdas de 30 cm.

## Seguridad y límites

- Prueba primero **AVANZA 10** y giros pequeños con suficiente espacio. Luego 30 y después 100 cm. Vigila los límites de la pista; este firmware **NO detecta obstáculos adicionales ni tiene evitación autónoma**.
- Si el MPU6050 deja de responder, el ESP32 cancela y frena. También corta el movimiento si se pierde el latido de Python.
- El PID tiene ganancias iniciales no calibradas físicamente con este MPU6050. El giro se cierra por yaw medido, pero patinaje, vibración, montaje inclinado, inercia y deriva pueden producir errores. Para evaluar ángulo real, usa referencia externa en el suelo.
- El archivo se preparó para Arduino-ESP32 3.x. Sin una placa física conectada, la compatibilidad y precisión finales deben confirmarse en tu Arduino IDE y robot; no atribuir simulación a un ensayo real.
- Si `GIRA 90` gira en dirección equivocada aun con `IMU` positiva a la izquierda, detén y comprueba SIGNO_MOTOR/driver, NO inviertas el signo del giro a ciegas.

## Pruebas sin motores

```powershell
py -m unittest discover -s tests -v
py panel_astar.py --analizar ejemplo_pista.jpg --orientacion norte --salida ruta.png
```

### Consola ligera (sin abrir la cámara ni la interfaz)

Si prefieres probar el sensor y las ruedas sin OpenCV/Tkinter, ejecuta:

```powershell
py consola_robot.py COM7
```

Dentro escribe `CALIMU`, `IMU`, `ARMAR`, `AVANZA 100`, `GIRA 90`, `GIRA -90`. Durante una orden usa Ctrl+C para STOP. La consola es opcional: el panel sigue teniendo todos esos comandos.
