import sys
import unittest
import random
from pathlib import Path

sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
from astar import astar
from mapa_foto import bfs, ruta_a_movimientos,detectar_tablero, NOMBRES_DIRECCION, PASOS
from panel_astar import cargar_imagen

class Pruebas(unittest.TestCase):
    def test_pista_real(self):
        p=Path(__file__).resolve().parents[1]/'ejemplo_pista.jpg'
        mat=detectar_tablero(cargar_imagen(p),5,5).celdas
        self.assertEqual(mat[3][0],'I')
        self.assertEqual(mat[0][4],'M')
        self.assertEqual(mat[1][4],'#')
        ruta=astar(mat)
        self.assertEqual(len(ruta)-1,7)
        self.assertEqual([x.comando for x in ruta_a_movimientos(ruta,0)],
            ['AVANZA 90','GIRA -90','AVANZA 120'])
        for r,c in ruta:
            self.assertNotEqual(mat[r][c],'#')

    def test_random_optimal(self):
        rng=random.Random(321)
        for i in range(500):
            n,m=rng.randint(3,15),rng.randint(3,15)
            mat=[['#' if rng.random()<.29 else '.' for _ in range(m)] for _ in range(n)]
            mat[0][0]='I';mat[-1][-1]='M'
            try:
                ref=bfs(mat)
            except ValueError:
                with self.assertRaises(ValueError):astar(mat)
            else:
                ruta=astar(mat)
                self.assertEqual(len(ruta),len(ref))
                self.assertEqual(ruta[0],(0,0))
                self.assertEqual(ruta[-1],(n-1,m-1))
                for a,b in zip(ruta,ruta[1:]):
                    self.assertEqual(abs(a[0]-b[0])+abs(a[1]-b[1]),1)
                    self.assertNotEqual(mat[b[0]][b[1]],'#')

    def test_cuatro_direcciones(self):
        mat=[['.','.','M'],['.','#','.'],['I','.','.']]
        ruta=astar(mat)
        for o in range(4):
            cmds=ruta_a_movimientos(ruta,o)
            self.assertTrue(cmds)
            self.assertEqual(sum(x.celdas_avanzadas for x in cmds),len(ruta)-1)
            self.assertTrue(all(x.comando.startswith(('AVANZA ','GIRA ')) for x in cmds))

    def test_imposible(self):
        with self.assertRaises(ValueError):astar([['I','#','M']])
    def test_colores_invalidos(self):
        with self.assertRaises(ValueError):astar([['I','I'],['.','M']])

if __name__=='__main__':unittest.main()
