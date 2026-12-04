"""A* para grillas de coste unitario (30 cm por celda).

Representación: . libre, I inicio (azul), M meta (rojo), # bloqueado.
Se permiten cuatro movimientos ortogonales; no hay diagonales.
La heurística Manhattan es admisible y consistente para estos costes.
"""
from __future__ import annotations
import heapq
from itertools import count
from mapa_foto import PASOS, validar_mapa


def astar(matriz):
    inicio, meta = validar_mapa(matriz)
    n, m = len(matriz), len(matriz[0])
    def h(p):
        return abs(p[0] - meta[0]) + abs(p[1] - meta[1])
    orden = count()
    cola = [(h(inicio), 0, next(orden), inicio)]
    costo = {inicio: 0}
    padre = {inicio: None}
    while cola:
        _, g, _, u = heapq.heappop(cola)
        if g != costo[u]:
            continue  # descartar entradas obsoletas
        if u == meta:
            ruta = []
            while u is not None:
                ruta.append(u)
                u = padre[u]
            return list(reversed(ruta))
        for dr, dc in PASOS:
            v = u[0] + dr, u[1] + dc
            if 0 <= v[0] < n and 0 <= v[1] < m and matriz[v[0]][v[1]] != '#':
                nuevo = g + 1
                if nuevo < costo.get(v, float('inf')):
                    costo[v] = nuevo
                    padre[v] = u
                    heapq.heappush(cola, (nuevo + h(v), nuevo, next(orden), v))
    raise ValueError('No existe camino desde el inicio hasta la meta.')
