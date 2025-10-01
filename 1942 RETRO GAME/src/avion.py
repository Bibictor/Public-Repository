"""
Created by Víctor Martínez in nov 2022
Universidad Carlos III de Madrid
"""
from proyectil import Proyectil
import pyxel


class Avion:
    """Esta clase almacena la información necesaria para nuestro
    avión."""

    def __init__(self, x: int, y: int):
        """ Este método crea el objeto avión
        @param x -> la posición x inicial del avión
        @param y -> la posición y inicial del avión
        """
        self.x = x
        self.y = y

        # Aquí indicamos que la imagen del avión estará en el
        # primer banco, en la primera posición y tendrá 16x16 de tamaño
        self.sprite = (0, 0, 0, 25, 16)
        # Establecemos que tiene tres vidas al principio del juego
        self.vidas = 3
        self.num_disparos = 3

    def mover_horizontal(self, direccion: str, tamaño: int):
        """Esto es un ejemplo de un método para mover avión horizontalmente.
        Recibe la dirección y el tamaño del tablero"""
        # Calculamos el ancho del avión para poder hacer las comprobaciones
        # necesarias parar el avión antes de alcanzar el borde derecho
        tamaño_avion_x = self.sprite[3]
        if (direccion.lower() == "derecha" and
                self.x < tamaño - tamaño_avion_x):
            self.x += 3
        elif (direccion.lower() == "izquierda" and
              self.x > 0):
            self.x -= 3

    def mover_vertical(self, direccion: str, tamaño: int):
        """Esto es un ejemplo de un método para mover avión horizontalmente.
        Recibe la dirección y el tamaño del tablero"""
        # Calculamos el alto del avión para poder hacer las comprobaciones
        # necesarias parar el avión antes de alcanzar el borde
        tamaño_avion_y = self.sprite[4]
        if (direccion.lower() == "abajo" and
                self.y < tamaño - tamaño_avion_y):
            self.y += 2
        elif (direccion.lower() == "arriba" and
              self.y > 0):
            self.y -= 2
