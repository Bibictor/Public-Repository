"""
Created by Víctor Martínez in nov 2022 
Universidad Carlos III de Madrid
"""


class Enemigo:
    """Esta clase almacena la información necesaria para los enemigos. """

    def __init__(self, x: int, y: int, tipo: str):
        self.x = x
        self.y = y
        self.tipo = tipo
        self.sprite = ()

        if tipo == "REGULAR":
            self.sprite = (1, 56, 46, 15, 14)
        elif tipo == "ROJO":
            self.sprite = (0, 0, 0, 16, 16)
        elif tipo == "BOMBARDERO":
            self.sprite = (0, 0, 0, 16, 16)
        elif tipo == "SUPERBOMBARDERO":
            self.sprite = (0, 0, 0, 16, 16)
