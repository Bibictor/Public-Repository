"""
Created by Víctor Martínez in nov 2022 
Universidad Carlos III de Madrid
"""
from proyectil import Proyectil
from avion import Avion
from fondo import Portavion
from fondo import Islas
from enemigos import Enemigo
import constantes
import pyxel
import random


class Tablero:
    """Esta clase contiene la información neceraria para
    representar el tablero"""

    def __init__(self, ancho: int, alto: int):
        """ Estos parámetros son el ancho y el alto del tablero"""
        # Inicializamos el objeto
        self.ancho = ancho
        self.alto = alto

        # Este bloque inicializa pyxel
        # Lo primero que tenemos que hacer es crear la pantalla, ver la API
        # para más parámetros
        pyxel.init(self.ancho, self.alto, title="1942")

        # Cargamos el fichero pyxres que vamos a usar
        pyxel.load("imagenes.pyxres")
        pyxel.image(0).load(0, 16, "imagenes/japon.jpg")
        pyxel.image(1).load(56, 0, "imagenes/1942.png")
        pyxel.image(1).load(56, 46, "imagenes/verde.png")
        pyxel.image(2).load(0, 120, "imagenes/Península-Ibérica2.jpg")
        pyxel.image(2).load(0, 0, "imagenes/logo2.png")

        # Creamos un avión en la mitad de la pantalla en x. En y estará en la
        # posición 200
        self.avion = Avion(self.ancho / 2 - 16, 200)

        # Creamos la munición:
        self.proyectiles = []

        # Creamos la lista de enemigos Regulares:
        self.enemigos_verdes = constantes.ENEMIGOS_REGULARES

        # Creamos el portaviones:
        self.portavion = Portavion(self.ancho / 2 - 28, self.alto / 2 - 10)
        # Creamos algunas islas:
        self.islas = []
        if random.randint(0, 1) == 0:
            self.islas.append(Islas(random.randint(0, 100), -200, 0))
        else:
            self.islas.append(Islas(random.randint(0, 170), -200, 1))
        # Para la pantalla de inicio:
        self.pantalla = 0

        # Ejecutamos el juego
        pyxel.run(self.update, self.draw)

    def update(self):
        """Este código se ejecuta cada frame, aquí invocamos
        los métodos que se actualizan los diferentes objetos"""

        if pyxel.btnp(pyxel.KEY_Q):
            pyxel.quit()
        # En la pantalla de inicio
        if self.pantalla == 0:
            if pyxel.btnr(pyxel.KEY_SPACE):
                self.pantalla = 1

        # En la pantalla del juego
        elif self.pantalla == 1:
            # Solo hacemos el movimiento horizontal del avión
            if pyxel.btn(pyxel.KEY_RIGHT):
                self.avion.mover_horizontal('derecha', self.ancho)
            if pyxel.btn(pyxel.KEY_LEFT):
                self.avion.mover_horizontal('izquierda', self.ancho)
            if pyxel.btn(pyxel.KEY_UP):
                self.avion.mover_vertical('arriba', self.alto)
            if pyxel.btn(pyxel.KEY_DOWN):
                self.avion.mover_vertical('abajo', self.alto)

            # Disparos del jugador:
            if pyxel.btnr(pyxel.KEY_SPACE):
                self.proyectiles.append(Proyectil(self.avion.x, self.avion.y))

            for disparo in self.proyectiles:
                if disparo.y < 256 and disparo.y > 0:
                    disparo.y -= 6
                else:
                    self.proyectiles.remove(disparo)

            # Generador de islas:
            for terreno in self.islas:
                if terreno.y == 110:
                    if random.randint(0, 1) == 0:
                        self.islas.append(Islas(random.randint(0, 100), -150, 0))
                    else:
                        self.islas.append(Islas(random.randint(0, 170), -150, 1))
                    if terreno.y > 256:
                        self.islas.remove(terreno)
            # Enemigos verdes:
            for verde in self.enemigos_verdes:
                if verde.y > 256:
                    self.enemigos_verdes.remove(verde)
                """if verde.x == self.proyectiles[0].x and verde.y == \
                        self.proyectiles[0].y:
                    self.enemigos_verdes.remove(verde)"""


    def __pintarAvion(self):
        pyxel.blt(self.avion.x, self.avion.y, *self.avion.sprite, colkey= 5)

    def pintarproyectiles(self):
        for disparo in self.proyectiles:
            pyxel.blt(disparo.x + 12, disparo.y - 8, *disparo.sprite)

    def __pintarEnemigos(self):
        for element in self.enemigos:
            pyxel.blt(element.x, element.y, *element.sprite)

    def pintar_portaviones(self):
        pyxel.blt(self.portavion.x, self.portavion.y, *self.portavion.sprite)
        self.portavion.y += 1

    def pintar_islas(self):
        for terreno in self.islas:
            pyxel.blt(terreno.x, terreno.y, *terreno.sprite, colkey=7)
            terreno.y += 1
    def pintar_verdes(self):
        for verde in self.enemigos_verdes:
            pyxel.blt(verde.x, verde.y, *verde.sprite, colkey=0)
            verde.y += 1


    def draw(self):
        """Este código se ejecuta también cada frame, aquí deberías dibujar los
        objetos
        """
        if self.pantalla == 0:
            pyxel.cls(1)
            pyxel.text(self.ancho / 2 - 35, 210, "PUSH SPACE TO "
                        "START", pyxel.frame_count % 16)
            pyxel.text(self.ancho / 2 - 28, 225, "ONE PLAYER ONLY",
                       pyxel.frame_count % 16)
            pyxel.blt((self.ancho - 173) / 2, 150, 1, 56, 0, 173, 46, colkey=0)
            pyxel.blt((self.ancho - 147) / 2, 10, 2, 0, 0, 155, 121, colkey=5)

        elif self.pantalla == 1:
            pyxel.cls(5)
            self.pintar_portaviones()
            self.pintar_islas()

            """Dibujamos el avión tomando los valores del objeto avión
            Los parámetros son x, y en la pantalla  y una tupla que contiene: 
            el número del banco de imágenes, la x e y de la imagen en el banco 
            y el tamaño de la imagen"""
            self.__pintarAvion()
            self.pintarproyectiles()
            self.pintar_verdes()
            #self.__pintarEnemigos()

