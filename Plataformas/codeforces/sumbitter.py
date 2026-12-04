import os
import time
import re
from selenium import webdriver
from selenium.webdriver.common.by import By
from selenium.webdriver.chrome.options import Options
from selenium.webdriver.support.ui import WebDriverWait
from selenium.webdriver.support import expected_conditions as EC

# ==================== CONFIGURACIÓN ====================
CARPETA_CPP = r"C:\Users\Victo\Desktop\DevHub\ICPC\codeforces\Codeforces Rating less 1300"  
# =======================================================

# Base de datos local de los problemas del Ladder < 1300 de A2OJ
LADDER_DB = {
    "youngphysicist": (69, "A"),
    "beautifulmatrix": (263, "A"),
    "queueattheschool": (266, "B"),
    "borze": (32, "B"),
    "beautifulyear": (271, "A"),
    "lightsout": (275, "A"),
    "wordcapitalization": (281, "A"),
    "word": (59, "A"),
    "nearlyluckynumber": (110, "A"),
    "ultrafastmathematician": (61, "A"),
    "panoramixsprediction": (80, "A"),
    "stonesonthetable": (266, "A"),
    "perfectpermutation": (233, "A"),
    "arrivalofthegeneral": (144, "A"),
    "insomniacure": (148, "A"),
    "boyorgirl": (236, "A"),
    "cupboards": (248, "A"),
    "iloveusername": (155, "A"),
    "tram": (116, "A"),
    "helpmefatima": (116, "A"),
    "isyourhorseshoeontheotherhoof": (228, "A"),
    "isyourhorseshoeontheotherhoof?": (228, "A"),
    "puzzles": (337, "A"),
    "evenodds": (318, "A"),
    "hq9+": (133, "A"),
    "football": (96, "A"),
    "twobagsofpotatoes": (239, "A"),
    "translation": (41, "A"),
    "magicnumbers": (320, "A"),
    "jeffanddigits": (352, "A"),
    "sale": (34, "B"),
    "dimaandfriends": (272, "A"),
    "jzzhuandchildren": (450, "A"),
    "effectiveapproach": (227, "B"),
    "petrandbook": (139, "A"),
    "amusingjoke": (141, "A"),
    "dubstep": (208, "A"),
    "businesstrip": (149, "A"),
    "thenumberofpositions": (124, "A"),
    "kitaharaharukisgift": (433, "A"),
    "kstring": (219, "A"),
    "parallelepiped": (224, "A"),
    "littleelephantandrozdil": (205, "A"),
    "bicyclechain": (215, "A"),
    "systemofequations": (214, "A"),
    "cardswithnumbers": (254, "A"),
    "boysandgirls": (253, "A"),
    "shooshunsandsequence": (222, "A"),
    "cinemaline": (300, "A"),
    "dzyloveschessboard": (445, "A"),
    "comparingstrings": (186, "A"),
    "littleelephantandbits": (258, "A"),
    "jzzhuandsequences": (450, "B"),
    "airport": (218, "B"),
    "bigsegment": (242, "B"),
    "easynumberchallenge": (236, "B"),
    "fence": (363, "B"),
    "hungrysequence": (313, "B"),
    "increaseanddecrease": (246, "B"),
    "jeffandperiods": (352, "B"),
    "letter": (43, "B"),
    "littlegirlandgame": (276, "B"),
    "pashmakandflowers": (459, "B"),
    "presentfromlena": (118, "B"),
    "sail": (298, "B"),
    "showerline": (431, "B"),
    "unluckyticket": (160, "B"),
    "xeniaandringroad": (339, "B"),
    "addingdigits": (260, "A"),
    "softdrinking": (151, "A"),
    "supercentralpoint": (165, "A"),
    "dragons": (230, "A"),
    "reconnaissance2": (34, "A"),
    "serejaandbottles": (315, "A"),
    "pythagoreantheoremii": (304, "A"),
    "ranklist": (166, "A"),
    "domino": (353, "A"),
    "littleelephantandfunction": (221, "A"),
    "tl": (350, "A"),
    "watermelon": (4, "A"),
    "waytoolongwords": (71, "A")
}

print("Conectando con tu ventana de Chrome activa...")
try:
    chrome_options = Options()
    chrome_options.add_experimental_option("debuggerAddress", "127.0.0.1:9222")
    driver = webdriver.Chrome(options=chrome_options)
    wait = WebDriverWait(driver, 15)
    print("¡Conectado exitosamente!")
except Exception as e:
    print(f"❌ Error al conectar con Chrome: {e}")
    exit()

try:
    archivos = [f for f in os.listdir(CARPETA_CPP) if f.endswith('.cpp')]
    
    if not archivos:
        print(f"⚠️ No se encontraron archivos .cpp en la ruta: {CARPETA_CPP}")
        exit()
        
    for archivo in archivos:
        # CORRECCIÓN AQUÍ: Obtenemos el texto del nombre quitando el .cpp usando el índice [0]
        nombre_puro = os.path.splitext(archivo)[0]
        
        # Quitar el prefijo de la letra (ej: "A. Adding Digits" -> "Adding Digits")
        nombre_limpio = re.sub(r'^[A-Z]\.\s*', '', nombre_puro)
        
        # Normalizar el string eliminando espacios y caracteres raros
        nombre_archivo_normalizado = "".join(nombre_limpio.split()).lower()
        nombre_archivo_normalizado = re.sub(r'[^a-z0-9+?]', '', nombre_archivo_normalizado)
        
        if "username" in nombre_archivo_normalizado or "love" in nombre_archivo_normalizado:
            nombre_archivo_normalizado = "iloveusername"
        if "horseshoe" in nombre_archivo_normalizado:
            nombre_archivo_normalizado = "isyourhorseshoeontheotherhoof"

        # Buscar en nuestra Base de Datos del Ladder
        if nombre_archivo_normalizado not in LADDER_DB:
            print(f"⚠️ Saltando '{archivo}': No registrado localmente (Buscado como: '{nombre_archivo_normalizado}').")
            respuesta = input("¿Quieres introducir el Contest ID y Letra manualmente? (s/n): ")
            if respuesta.lower() == 's':
                c_id = input("Introduce el Contest ID (ej: 260): ")
                p_letra = input("Introduce la Letra (ej: A): ").upper()
                contest_id, problem_letter = int(c_id), p_letra
            else:
                continue
        else:
            contest_id, problem_letter = LADDER_DB[nombre_archivo_normalizado]
        
        print(f"\n🚀 Mapeado Local: '{nombre_puro}' -> Contest {contest_id}, Problema {problem_letter}")
        print(f"Enviando al juez de Codeforces...")
        
        # Ahora sí, el string se concatena de forma totalmente limpia e impecable
        url_envio = f"https://codeforces.com{contest_id}/submit"
        driver.get(url_envio)
        
        # Esperar que cargue la interfaz
        wait.until(EC.presence_of_element_located((By.NAME, "submittedProblemIndex")))
        
        # Seleccionar el problema
        select_problem = driver.find_element(By.NAME, "submittedProblemIndex")
        select_problem.send_keys(problem_letter)
        
        # Subir tu código fuente .cpp de Neovim
        input_file = driver.find_element(By.NAME, "sourceFile")
        ruta_completa = os.path.join(CARPETA_CPP, archivo)
        input_file.send_keys(ruta_completa)
        
        # Presionar el botón Submit
        driver.find_element(By.CLASS_NAME, "submit").click()
        
        # Pausa obligatoria antispam de 35 segundos para cuidar tu cuenta
        print("✅ Subido con éxito. Esperando 35 segundos para el siguiente archivo...")
        time.sleep(35)
        
    print("\n🎉 ¡Excelente! Todos tus ejercicios del ladder han sido subidos correctamente.")

except Exception as e:
    print(f"❌ Ocurrió un error inesperado durante la automatización: {e}")
