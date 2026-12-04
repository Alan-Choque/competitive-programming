from PIL import Image
import glob

# Busca todos los PNG dentro de tu carpeta testcases
for file in glob.glob("testcases/*.png"):
    img = Image.open(file).convert('L') # Escala de grises
    w, h = img.size
    out_name = file.replace('.png', '.txt') # Cambia la extensión
    
    with open(out_name, 'w') as f:
        f.write(f"{h} {w}\n")
        for y in range(h):
            # 1 es negro (lo que buscamos), 0 es blanco
            row = "".join(['1' if img.getpixel((x, y)) < 128 else '0' for x in range(w)])
            f.write(row + "\n")
    print(f"Traducido: {file} -> {out_name}")