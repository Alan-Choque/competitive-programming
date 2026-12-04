import sys
from pathlib import Path
sys.path.insert(0,str(Path(__file__).resolve().parents[1]))
import tkinter as tk
from panel_astar import PanelMapa
p=Path(__file__).resolve().parents[1]
r=tk.Tk()
panel=PanelMapa(r,str(p/'ejemplo_pista.jpg'),1,5,5)
assert len(panel.ruta)==8, panel.ruta
assert [x.comando for x in panel.ordenes]==['AVANZA 90','GIRA -90','AVANZA 120']
r.update_idletasks();r.update()
print('GUI OK, ruta:',[x.comando for x in panel.ordenes]);panel.cerrar()
