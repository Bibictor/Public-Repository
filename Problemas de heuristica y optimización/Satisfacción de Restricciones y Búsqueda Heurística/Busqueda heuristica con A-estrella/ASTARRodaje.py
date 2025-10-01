import sys
import time

class Nodo:
    def __init__(self, posiciones, g, h, padre=None, id_avion=None):

        # Posiciones actuales de los aviones
        self.posiciones = posiciones
        # Coste desde el inicio
        self.g = g
        # Coste de la heuristica
        self.h = h
        # Nodo anterior para luego hacer el camino a la inversa
        self.padre = padre
        

class Abierta:
    
    def __init__(self):
        self.lista = []
    
    def añadir(self, nodo):
       
        # Añadimos un nodo al inicio de la lista y la ordenamos por f(n) = g(n) + h(n)
        self.lista.append(nodo)
        self.lista.sort(key=lambda x: x.g + x.h)
    
    def extraer_nodo_turno(self):

        return self.lista.pop(0)
                             

def calcular_heuristica(posiciones, objetivos, num_heuristica):
    
    if num_heuristica == 1:
        # Heurística 1: Distancia Manhattan
        return sum(abs(px - ox) + abs(py - oy) for (px, py), (ox, oy) in zip(posiciones, objetivos))
    elif num_heuristica == 2:
        # Heurística 2: Distancia Euclidiana
        return sum(((px - ox)**2 + (py - oy)**2)**0.5 for (px, py), (ox, oy) in zip(posiciones, objetivos))
    else:
        raise ValueError("El número de heurística debe ser 1 o 2")
    
def generar_tableros_posibles(sucesores, nodo):
    # Esta funcion realizara todas las combinaciones de sucesores, creando asi todos los movimientos posibles en el tablero

    # Si no hay sucesores devolvemos una lista vacia
    if not sucesores:
        return [[]]

    pila = [(0, [])]  # (índice de avión, combinación parcial)
    tablero_con_colisiones = []

    while pila:
        numero_avion, combinacion_actual = pila.pop()

        # Si hemos procesado todos los aviones, agregamos la combinación completa
        if numero_avion == len(sucesores):
            tablero_con_colisiones.append(combinacion_actual)
            continue

        # Agregar a la pila todas las posibilidades del avión actual
        for movimiento in sucesores[numero_avion]:
            pila.append((numero_avion + 1, combinacion_actual + [movimiento]))

    tablero_sin_colisiones = []
    for tablero in tablero_con_colisiones:
        if no_hay_colision(tablero, nodo.posiciones):
            tablero_sin_colisiones.append(tablero)

    return tablero_sin_colisiones

def generar_sucesores_individuales(posicion, mapa):
    
    # Lista para los sucesores validos, contiene posiciones nuevas, cote y 
    # el numero del avion que realiza el movimiento
    sucesores = []
    x, y = posicion

    # Movimientos derecha, izquierda, abajo, arriba
    movimientos = [(0, 1), (0, -1), (1, 0), (-1, 0)]  

    # Iteramos en las posiciones de todos los aviones y
    # realizamos los movimientos en cada uno
    
    for dx, dy in movimientos:
        nx, ny = x + dx, y + dy
        
        # Comprobamos si queremos añadir el movimiento
        if es_valida(nx, ny, mapa):
            sucesores.append((nx, ny))  
            
    # Ademos añadimos el movimiento de esperar solo si la casilla del avion no es amarilla
    if mapa[x][y] != 'A':

        sucesores.append(posicion) 
        
            
    return sucesores

def es_valida(x, y, mapa):
    
    # Comprobamos que el movimiento este dentro del tablero
    if 0 <= x < len(mapa) and 0 <= y < len(mapa[0]):
        
        # Comprobamos que no sea una celda gris
        return mapa[x][y] != 'G'
    return False

def no_hay_colision(tablero, posiciones):
    # Realizamos una lista de colisiones y utilizaremos su len como contador
    contador_colision = []

    # Iteramos en las posiciones del nodo actual para compararlas con el movimiento del tablero
    for i, nodo_posicion in enumerate(posiciones):
        for j, tablero_posicion_1 in enumerate(tablero):

            # Si las posiciones del tablero son las mismas que las del nodo y no estamos en la misma iteracion entonces es una colision 
            if tablero_posicion_1 == nodo_posicion:
                if i != j:
                    if posiciones[j] == tablero[i]:
                        contador_colision.append(posiciones[j])
                    if len(contador_colision) > 1:
                        return False
            # Ademas comparamos las posiciones del tablero con sigo mismas para que no haya colisiones entre distintos aviones
            for n, tablero_posicion_2 in enumerate(tablero):
                if n!= j:
                    if tablero_posicion_1 == tablero_posicion_2:
                        return False
    return True


def ver_camino_tomado(nodo, n):
    
    # Realizamos el camino a la inversa
    camino = []
    while nodo is not None:
        camino.append(nodo.posiciones)
        nodo = nodo.padre  # Ir al nodo padre
        
    # Damos la vuelta a la lista  
    camino = camino[::-1]

    # Camino realmente solo tiene los movimiento por turnos de los aviones
    # Ahora tenemos que añadir las flechas y las w
    solucion = []
    makespan = 0

    for j in range(n):

        # Comparamos cada avion en un movimiento con el siguiente y añadimos a la lista
        # la correspondiente flecha si el valor es distinto o la w si el valor es el mismo
        solucion_individual = []
        for i in range(len(camino) - 1):
            
            # Calcula la diferencia de x e y entre un paso y el siguiente ed cada avion y lo guarda como tupla
            diferencia = (list(camino[i][j])[0] - list(camino[i+1][j])[0], list(camino[i][j])[1] - list(camino[i+1][j])[1] )
          
            # Dependiendo del movimiento añadimos un simbolo u otro
            solucion_individual.append(camino[i][j])
            if diferencia == (0, 1):
                solucion_individual += ("←")
            elif diferencia == (1, 0):
                solucion_individual += ("↑")
            elif diferencia == (0, -1):
                solucion_individual += ("→")
            elif diferencia == (-1, 0):
                solucion_individual += ("↓")
            elif diferencia == (0, 0):
                solucion_individual += ("w")
    
        # Añadimos la ultima posicion a la solucion
        solucion_individual.append(camino[len(camino) - 1][j])

        # Añadimos la solucion de cada avion a una lista global
        solucion.append(solucion_individual)

        # Nodos expandidos + flecha y w
        makespan = max(makespan, len(solucion_individual))
    
    return solucion , makespan 

def a_star(inicio, objetivos, mapa, num_heuristica, n):
    
    # Generamos una lista abierta
    abierta = Abierta()
    # Generamos una lista cerrada (contiene nodos ya visitados)
    # Usamos set en vez de una lista normal para no tener repeticiones
    cerrada = set()
    # Generamos nodo inicial el cual contiene todo el tablero en posicion inicial
    nodo = Nodo(inicio, 0, calcular_heuristica(inicio, objetivos, num_heuristica))
    abierta.añadir(nodo)
    # Usamos el contador turno para que en cada paso un avion haga un movimiento. 
    # Esto lo hemos realizado de esta forma para que los waits se realicen correctamente

    contador_nodos = 0

    while not len(abierta.lista) == 0:
        
        # Sacamos de la lista abierta el nodo del avion al que le toca su turno
        nodo = abierta.extraer_nodo_turno()
        contador_nodos += 1

        # Cuando hemos llegado a la meta terminamos
        if nodo.posiciones == objetivos:
            return contador_nodos, ver_camino_tomado(nodo, n)
        
        # Si ya hemos visitado este nodo lo ignoramos
        if tuple(nodo.posiciones) in cerrada:
            continue
        
        cerrada.add(tuple(nodo.posiciones))

        # Para cada avion genero sus sucesores individuales validos y los añado a los totales
        sucesores_totales = []
        for posicion in nodo.posiciones:
            sucesores_totales.append(generar_sucesores_individuales(posicion, mapa))

        # Generamos todas las combinaciones de sucesores quitando las que generan colisiones
        for tablero in generar_tableros_posibles(sucesores_totales, nodo):
            # Para cada posicion posible en el siguiente paso 
            # calculamos la heuristica, generamos un nodo y los añadimos a las lista abierta
            h = calcular_heuristica(tablero, objetivos, num_heuristica)
            nodo_hijo = Nodo(tablero, nodo.g + 1, h, nodo)
            abierta.añadir(nodo_hijo)

    # Si no encontramos ninguna solucion    
    return None, (None, None)

def leer_archivo_rodaje(ruta_archivo):
    
    with open(ruta_archivo, 'r') as archivo:

        n_aviones = int(archivo.readline().strip())
        
        aviones_inicio = []
        aviones_objetivo = []

        for _ in range(n_aviones):

            linea = archivo.readline().strip()
            inicio, final = linea.split()

            x_inicial, y_inicial = map(int, inicio[1:-1].split(','))
            x_final, y_final = map(int, final[1:-1].split(','))

            aviones_inicio.append((x_inicial, y_inicial))
            aviones_objetivo.append((x_final, y_final))

        # El mapa es una matriz
        mapa = []
        for linea in archivo:

            mapa.append(linea.strip().split(';'))


        # Devolvemos un diccionario con todas la variables
        return {
            'n_aviones': n_aviones,
            'aviones_inicio': aviones_inicio,
            'aviones_objetivo': aviones_objetivo,
            'mapa': mapa
        }


def main():

    # Usamos sys para leer los argumentos
    if len(sys.argv) != 3:
        print("Uso correcto: python ASTARRodaje.py <ruta_del_mapa> <valor_extra>")
        sys.exit(1)

    # Numero de heuristica
    num_h = int(sys.argv[2]) 
    
    # Resto de datos del problema
    datos = leer_archivo_rodaje(sys.argv[1])

    # Organizacion de datos en variables

    # Numero de aviones
    n = datos['n_aviones']
    # Lista de posiciones iniciales de los aviones
    inicio = datos['aviones_inicio']
    # Lista de posiciones finales de los aviones
    objetivos = datos['aviones_objetivo']
    # Mapa
    mapa = datos['mapa']

    # Iniciamos un cronometro
    tiempo_inicio = time.time()
    contador_nodos, tupla_resultado = a_star(inicio, objetivos, mapa, num_h, n)

    # Paramos el cronometro
    tiempo_fin = time.time()

    # Calculamos el tiempo total
    tiempo_ejecucion = tiempo_fin - tiempo_inicio

    solucion = tupla_resultado[0]

    # Quitamos la extension al archivo para utilizarlo en el aoutput y en el stat
    sin_extension = ".".join(sys.argv[1].split(".")[:-1])

    if solucion is not None:

        # Calculamos el makespan real ya que no hay que contar los simbolos
        makespan = (tupla_resultado[1] // 2) if tupla_resultado[1] % 2 == 0 else (tupla_resultado[1] // 2) + 1

        h_inicial = calcular_heuristica(inicio, objetivos, num_h)

        with open(sin_extension + '-' + sys.argv[2] + '.output', 'w', encoding='utf-8') as archivo:
            for i in range(n):
                for j in range(len(solucion[i])):
                    archivo.write(str(solucion[i][j]) + " ")
                archivo.write("\n")
        
        with open(sin_extension + '-' + sys.argv[2] + '.stat', 'w', encoding='utf-8') as archivo:
                
                archivo.write("Tiempo total: " + str(tiempo_ejecucion) + "\n") 
                archivo.write("Makespan: " + str(makespan) + "\n") 
                archivo.write("h inicial: " + str(h_inicial) + "\n")
                archivo.write("Nodos expandidos: " + str(contador_nodos) + "\n")
    else:
        with open(sin_extension + '-' + sys.argv[2] + '.output', 'w', encoding='utf-8') as archivo:
            archivo.write("No tiene solución")
    
   

if __name__ == "__main__":
    main()

