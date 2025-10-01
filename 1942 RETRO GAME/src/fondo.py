"""
Created by Víctor Martínez in nov 2022
Universidad Carlos III de Madrid
"""

class Portavion:
    """Esta clase almacena la informacion necesaria para el portaviones """

    def __init__(self, x: int, y: int):

        self.x = x
        self.y = y
        self.sprite = (1, 0, 0, 56, 128)


class Islas:
    """Esta clase almacena la informacion necesaria para las islas """

    def __init__(self, x: int, y: int, tipo: int):
        self.x = x
        self.y = y
        if tipo == 0:
            self.sprite = (0, 0, 16, 152, 135)
        if tipo == 1:
            self.sprite = (2, 0, 120, 86, 86)
