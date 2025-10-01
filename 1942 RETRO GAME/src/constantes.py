"""
Created by Víctor Martínez in nov 2022
Universidad Carlos III de Madrid
"""
import random
from enemigos import Enemigo
# Módulo que agrupa las contantes que se van a usar en el juego.
ANCHO = 256
ALTO = 256

# Enemigos
ENEMIGOS_REGULARES = []
Y = -100
for i in range(20):
    ENEMIGOS_REGULARES.append(Enemigo(random.randint(0, 240), Y, "REGULAR"))
    Y -= 100
