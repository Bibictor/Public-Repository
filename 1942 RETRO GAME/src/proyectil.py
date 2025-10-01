"""
Created by Víctor Martínez in nov 2022 
Universidad Carlos III de Madrid
"""
import pyxel


class Proyectil:
    """Esta clase almacena la información necesaria para nuestros
    proyectiles"""

    def __init__(self, x: int, y: int):
        """ Este método crea el objeto avión
        @param x -> la posición x inicial del avión
        @param y -> la posición y inicial del avión
        """
        self.x = x
        self.y = y

        # Aquí indicamos que la imagen de los proyectiles que estarán en el
        # primer banco, en la posicion 32 y tendrá 2x10 de tamaño
        self.sprite = (0, 32, 0, 2, 10)
