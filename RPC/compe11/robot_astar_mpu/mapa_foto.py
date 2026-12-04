"""Mapa de una pista cuadriculada a partir de una foto, perspectiva y BFS.

Celda: '.' libre, 'I' inicio azul, 'M' meta roja, '#' obstaculo negro.
Coordenadas en formato (fila, columna), ambos desde cero.
Orientaciones 0=N(arriba de foto), 1=E, 2=S, 3=O.
"""
from __future__ import annotations

from collections import deque
from dataclasses import dataclass
import math
from typing import Sequence

import cv2
import numpy as np

NOMBRES_DIRECCION = ('Norte (arriba)', 'Este (derecha)', 'Sur (abajo)', 'Oeste (izquierda)')
PASOS = ((-1, 0), (0, 1), (1, 0), (0, -1))


@dataclass
class DeteccionMapa:
    tablero: np.ndarray
    celdas: list[list[str]]
    esquinas: np.ndarray
    advertencias: list[str]
    puntuaciones: list[list[dict]]


def ordenar_esquinas(puntos: Sequence[Sequence[float]]) -> np.ndarray:
    pts = np.asarray(puntos, dtype=np.float32).reshape(4, 2)
    # TL, TR, BR, BL incluso con una pequena rotacion respecto de la foto.
    suma = pts.sum(axis=1)
    diferencia = pts[:, 0] - pts[:, 1]
    idx = [int(np.argmin(suma)), int(np.argmax(diferencia)),
           int(np.argmax(suma)), int(np.argmin(diferencia))]
    if len(set(idx)) != 4:
        raise ValueError('Esquinas ambiguas; seleccionalas manualmente en orden TL, TR, BR, BL.')
    return pts[idx]


def esquinas_automaticas(imagen: np.ndarray) -> np.ndarray:
    """Busca el contorno oscuro conectado de la cuadrícula; falla de forma explicita.

    Diseñado para tableros de líneas negras sobre fondo claro, fotografiados
    enteros. Si hay objetos que se confundan con el contorno, usar 4 esquinas.
    """
    alto, ancho = imagen.shape[:2]
    if alto < 180 or ancho < 180:
        raise ValueError('Imagen demasiado pequena para detectar la cuadrícula.')
    escala = min(1.0, 1500.0 / max(alto, ancho))
    im = cv2.resize(imagen, None, fx=escala, fy=escala) if escala < 1 else imagen
    gris = cv2.cvtColor(im, cv2.COLOR_BGR2GRAY)
    area_total = im.shape[0] * im.shape[1]
    candidatos = []
    for umbral in (65, 80, 100):
        oscuro = np.uint8(gris < umbral)
        # Cierra pequenas interrupciones en las lineas de la cuadrícula.
        oscuro = cv2.morphologyEx(oscuro, cv2.MORPH_CLOSE,
                                  np.ones((5, 5), np.uint8))
        cuantos, etiquetas, stats, _ = cv2.connectedComponentsWithStats(oscuro, 8)
        for etiqueta in np.argsort(stats[1:, cv2.CC_STAT_AREA])[-8:] + 1:
            x, y, w, h, pixeles = [int(t) for t in stats[etiqueta]]
            if w < im.shape[1] * .36 or h < im.shape[0] * .30:
                continue
            if pixeles < area_total * .012:
                continue
            comp = np.uint8(etiquetas[y:y+h, x:x+w] == etiqueta) * 255
            contornos, _ = cv2.findContours(comp, cv2.RETR_EXTERNAL, cv2.CHAIN_APPROX_SIMPLE)
            if not contornos:
                continue
            curva = cv2.convexHull(max(contornos, key=cv2.contourArea))
            perimetro = cv2.arcLength(curva, True)
            aprox = cv2.approxPolyDP(curva, .018 * perimetro, True)
            if len(aprox) != 4:
                continue
            esquinas = aprox.reshape(4, 2).astype(np.float32) + (x, y)
            try:
                esquinas = ordenar_esquinas(esquinas)
            except ValueError:
                continue
            area = cv2.contourArea(esquinas)
            if area < .15 * area_total or area > .94 * area_total:
                continue
            if not cv2.isContourConvex(esquinas.astype(np.int32)):
                continue
            # Prefiere contornos completos y rectangulares pero no cuadrados exactos:
            # la perspectiva puede volver trapecio el tablero.
            densidad = pixeles / max(area, 1)
            if not .015 < densidad < .85:
                continue
            candidatos.append((area, esquinas / escala))
    if not candidatos:
        raise ValueError('No pude encontrar el borde negro completo. Usa «Marcar 4 esquinas».')
    candidatos.sort(key=lambda x: x[0], reverse=True)
    return candidatos[0][1].astype(np.float32)


def rectificar(imagen: np.ndarray, filas: int, columnas: int,
               esquinas: Sequence[Sequence[float]]) -> np.ndarray:
    if filas < 2 or columnas < 2 or filas > 30 or columnas > 30:
        raise ValueError('Filas y columnas deben estar entre 2 y 30.')
    p = ordenar_esquinas(esquinas)
    tam = 150
    width, height = columnas * tam, filas * tam
    objetivo = np.float32([[0, 0], [width-1, 0], [width-1, height-1], [0, height-1]])
    m = cv2.getPerspectiveTransform(p, objetivo)
    return cv2.warpPerspective(imagen, m, (width, height),
                               flags=cv2.INTER_LINEAR, borderMode=cv2.BORDER_REPLICATE)


def clasificar_tablero(tablero: np.ndarray, filas: int, columnas: int):
    hsv = cv2.cvtColor(tablero, cv2.COLOR_BGR2HSV)
    h, w = hsv.shape[:2]
    resultado = []
    puntuaciones = []
    advertencias = []
    for r in range(filas):
        fila, valores = [], []
        for c in range(columnas):
            # Ignora bordes negros y sombras de las lineas; analiza interior.
            y0, y1 = int((r+.28)*h/filas), int((r+.72)*h/filas)
            x0, x1 = int((c+.28)*w/columnas), int((c+.72)*w/columnas)
            centro = hsv[y0:y1, x0:x1]
            H, S, V = cv2.split(centro)
            rojo = float(np.mean((((H <= 12) | (H >= 169)) & (S >= 95) & (V >= 65))))
            azul = float(np.mean(((H >= 94) & (H <= 140) & (S >= 75) & (V >= 38))))
            negro = float(np.mean(((V <= 105) & (S <= 110))))
            tasas = {'rojo': round(rojo, 3), 'azul': round(azul, 3),
                     'negro': round(negro, 3)}
            valores.append(tasas)
            mejor = max(tasas, key=tasas.get)
            # No inventar una celda especial por un punto de ruido.
            if tasas[mejor] >= .48:
                fila.append({'rojo': 'M', 'azul': 'I', 'negro': '#'}[mejor])
            else:
                fila.append('.')
                if tasas[mejor] > .18:
                    advertencias.append(f'Celda ({r+1},{c+1}) con color dudoso: revisala.')
        resultado.append(fila)
        puntuaciones.append(valores)
    return resultado, puntuaciones, advertencias


def detectar_tablero(imagen: np.ndarray, filas: int = 5, columnas: int = 5,
                     esquinas=None) -> DeteccionMapa:
    if imagen is None or imagen.size == 0:
        raise ValueError('No hay imagen.')
    p = esquinas_automaticas(imagen) if esquinas is None else ordenar_esquinas(esquinas)
    tablero = rectificar(imagen, filas, columnas, p)
    celdas, tasas, advertencias = clasificar_tablero(tablero, filas, columnas)
    return DeteccionMapa(tablero, celdas, p, advertencias, tasas)


def validar_mapa(matriz: Sequence[Sequence[str]]):
    if not matriz or not matriz[0]:
        raise ValueError('Mapa vacio.')
    n, m = len(matriz), len(matriz[0])
    if any(len(fila) != m for fila in matriz):
        raise ValueError('La matriz no es rectangular.')
    inicios = [(r, c) for r in range(n) for c in range(m) if matriz[r][c] == 'I']
    metas = [(r, c) for r in range(n) for c in range(m) if matriz[r][c] == 'M']
    if len(inicios) != 1 or len(metas) != 1:
        raise ValueError('Debe haber exactamente un inicio azul y una meta roja. Corrige el mapa con clics.')
    if any(x not in {'.', 'I', 'M', '#'} for fila in matriz for x in fila):
        raise ValueError('Hay celdas desconocidas.')
    return inicios[0], metas[0]


def bfs(matriz: Sequence[Sequence[str]]):
    inicio, meta = validar_mapa(matriz)
    n, m = len(matriz), len(matriz[0])
    padre = {inicio: None}
    cola = deque([inicio])
    while cola:
        actual = cola.popleft()
        if actual == meta:
            break
        for dr, dc in PASOS:
            vecino = (actual[0] + dr, actual[1] + dc)
            r, c = vecino
            if 0 <= r < n and 0 <= c < m and matriz[r][c] != '#' and vecino not in padre:
                padre[vecino] = actual
                cola.append(vecino)
    if meta not in padre:
        raise ValueError('No existe un camino desde inicio hasta meta.')
    ruta = []
    actual = meta
    while actual is not None:
        ruta.append(actual)
        actual = padre[actual]
    return ruta[::-1]


@dataclass(frozen=True)
class Movimiento:
    comando: str
    posicion: tuple[int, int]
    orientacion: int
    celdas_avanzadas: int


def ruta_a_movimientos(ruta: Sequence[tuple[int, int]], orientacion: int):
    if orientacion not in (0, 1, 2, 3):
        raise ValueError('Orientacion invalida: N=0 E=1 S=2 O=3')
    if len(ruta) < 2:
        return []
    resultado = []
    i = 0
    rumbo = orientacion
    while i < len(ruta)-1:
        a, b = ruta[i], ruta[i+1]
        diferencia = (b[0]-a[0], b[1]-a[1])
        if diferencia not in PASOS:
            raise ValueError('La ruta debe unir celdas adyacentes.')
        necesario = PASOS.index(diferencia)
        giro = (necesario-rumbo) % 4
        if giro:
            angulo = {1: 84, 2: 180, 3: -84}[giro] # positivo izquierda en firmware
            resultado.append(Movimiento(f'GIRA {angulo}', ruta[i], necesario, 0))
            rumbo = necesario
        j = i+1
        while j < len(ruta)-1 and (ruta[j+1][0]-ruta[j][0],
                                   ruta[j+1][1]-ruta[j][1]) == diferencia:
            j += 1
        # El firmware limita AVANZA a 300 cm (10 celdas) por orden.
        # Si la recta es mas larga, dividirla sin perder la ruta.
        k = i
        while k < j:
            fin = min(j, k+10)
            celdas = fin-k
            resultado.append(Movimiento(f'AVANZA {30*celdas}', ruta[fin], rumbo, celdas))
            k = fin
        i = j
    return resultado


def dibujar_plan(tablero: np.ndarray, matriz: Sequence[Sequence[str]],
                 ruta: Sequence[tuple[int, int]] | None = None,
                 posicion=None, orientacion=0, tam_max=650):
    """Crea vista ortogonal de la pista con celdas, ruta y posicion estimada."""
    filas, columnas = len(matriz), len(matriz[0])
    ratio = min(tam_max/tablero.shape[1], tam_max/tablero.shape[0], 1.3)
    ancho, alto = round(tablero.shape[1]*ratio), round(tablero.shape[0]*ratio)
    im = cv2.resize(tablero, (ancho, alto))
    capa = im.copy()
    for r in range(filas):
        for c in range(columnas):
            x0, y0 = int(c*ancho/columnas), int(r*alto/filas)
            x1, y1 = int((c+1)*ancho/columnas), int((r+1)*alto/filas)
            tipo = matriz[r][c]
            if tipo == 'I': color = (205, 100, 28)
            elif tipo == 'M': color = (57, 55, 230)
            elif tipo == '#': color = (25, 25, 28)
            else: color = (242, 242, 242)  # Una celda corregida a libre debe verse libre.
            cv2.rectangle(capa, (x0+2, y0+2), (x1-2,y1-2), color, -1)
    im = cv2.addWeighted(capa, .82, im, .18, 0)
    for r in range(filas+1):
        y = round(r*alto/filas)
        cv2.line(im, (0,y), (ancho,y), (20,20,20), 2)
    for c in range(columnas+1):
        x = round(c*ancho/columnas)
        cv2.line(im, (x,0), (x,alto), (20,20,20), 2)
    if ruta:
        puntos = [(round((c+.5)*ancho/columnas), round((r+.5)*alto/filas)) for r,c in ruta]
        if len(puntos)>1:
            cv2.polylines(im, [np.asarray(puntos,dtype=np.int32)], False, (0,220,235), max(3, int(ancho/180)))
        for punto in puntos:
            cv2.circle(im, punto, 4, (0,160,200), -1)
    for r in range(filas):
        for c in range(columnas):
            tipo = matriz[r][c]
            if tipo != '.':
                x, y = round((c+.5)*ancho/columnas), round((r+.5)*alto/filas)
                txt = {'I':'INI','M':'META','#':'X'}[tipo]
                cv2.putText(im,txt,(x-len(txt)*7,y+6),cv2.FONT_HERSHEY_SIMPLEX,.57,(255,255,255),2,cv2.LINE_AA)
    if posicion is not None:
        r,c=posicion
        x,y=round((c+.5)*ancho/columnas),round((r+.5)*alto/filas)
        cv2.circle(im,(x,y),max(8,int(ancho/40)),(255,190,0),-1)
        dr,dc=PASOS[orientacion]
        cv2.arrowedLine(im,(x,y),(round(x+dc*ancho/columnas*.28),round(y+dr*alto/filas*.28)),
                        (255,255,255),3,tipLength=.45)
    return im
