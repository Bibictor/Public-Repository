import sys
from constraint import Problem

def cargar_datos_linea_por_linea(archivo):
    with open(archivo, 'r') as file:
        n_franjas = int(file.readline().strip().split(":")[1].strip())
        
        dimensiones_linea = file.readline().strip()
        dimensiones = tuple(map(int, dimensiones_linea.split('x')))
        
        talleres_std_linea = file.readline().strip()
        talleres_std = [
            tuple(map(int, pos.strip('()').split(',')))
            for pos in talleres_std_linea.split(":")[1].split()
        ]
        
        talleres_spc_linea = file.readline().strip()
        talleres_spc = [
            tuple(map(int, pos.strip('()').split(',')))
            for pos in talleres_spc_linea.split(":")[1].split()
        ]
        
        parkings_linea = file.readline().strip()
        parkings = [
            tuple(map(int, pos.strip('()').split(',')))
            for pos in parkings_linea.split(":")[1].split()
        ]
        
        aviones = []
        for line in file:
            parts = line.strip().split('-')
            avion = {
                "id": int(parts[0]),
                "tipo": parts[1],
                "restr": parts[2] == 'T',
                "t1": int(parts[3]),
                "t2": int(parts[4])
            }
            aviones.append(avion)
    
    return n_franjas, dimensiones, talleres_std, talleres_spc, parkings, aviones

def crear_problema(franjas_horarias, talleres_std, talleres_spc, parkings, aviones, dimensiones):
    problema = Problem()

    # La variables son para cada avión en cada franja horaria
    # Sus dominios son todas las posiciones del tablero
    posiciones_validas = talleres_std + talleres_spc + parkings
    for avion in aviones:
        for franja in range(franjas_horarias):
            nombre_variable = f"A{avion['id']}_{franja}"
            problema.addVariable(nombre_variable, posiciones_validas)

    # Restriccion implicita: Hacer todas las tareas
    def hacer_todas_tareas(avion_iter, *posiciones):
        
        talleres = talleres_std + talleres_spc
        tareas_realizadas = 0

        # Para cada posicion de cada avion en cada franja contamos si esta en un taller
        for posicion in posiciones:
            if posicion in talleres:
                tareas_realizadas += 1

        # Comprobamos que este en un taller las mismas o mas veces que el numero de sus tareas
        if (int(avion_iter["t1"]) + int(avion_iter["t2"])) > tareas_realizadas:
            return False
        return True
    
    # Esta restriccion la llamamos por avion ya que necesitamos 
    # tener en los argumentos todas las franja de cada avion
    for avion in aviones:

        problema.addConstraint(lambda *posiciones, avion_iter=avion: hacer_todas_tareas(avion_iter, *posiciones), [f"A{avion['id']}_{franja}" for franja in range(franjas_horarias)])
                                                           
    # Restricción 2: Capacidad de los talleres y máximo 1 JUMBO por taller
    def restriccion_taller_max_2_aviones(*posiciones):
        
        # Contador para aviones normales en talleres
        conteo_por_taller = {}

        # Contador para aviones JMB en talleres
        conteo_por_taller_JMB = {}
        
        for i in range(len(posiciones)):
            if posiciones[i] not in conteo_por_taller:
                conteo_por_taller[posiciones[i]] = 0
                conteo_por_taller_JMB[posiciones[i]] = 0
            conteo_por_taller[posiciones[i]] += 1
           
            if aviones[i]["tipo"]== "JMB":
                conteo_por_taller_JMB[posiciones[i]] += 1 
        
        for posicion, conteo in conteo_por_taller.items():
            # Si hay mas de dos aviones o mas de un JMB
            if conteo > 2 or conteo_por_taller_JMB[posicion] > 1: 
                return False
            
        return True
    
    # Esta restricion la realizamos por franja ya que necesitamos el dominio de todos los aviones en cada franja
    for franja in range(franjas_horarias):
    
        problema.addConstraint(restriccion_taller_max_2_aviones, [f"A{avion['id']}_{franja}" for avion in aviones])
    
   
    # Restricción 3: Tareas tipo 2 requieren talleres especialistas
    
    for avion in aviones:    
        if avion['t2'] > 0:
            def requiere_spc(*variables):
                tareas2 = 0
                for i in range(len(variables)):
                    if variables[i] in talleres_spc:
                        tareas2  += 1
                
                # El numero de tareas que se hacen en SPC tiene que ser mayor o igual a t2 de cada avion
                if tareas2 < avion['t2']:
                    return False
                else:
                    return True
            
            # Esta restriccion se llama por avion ya que necesitamos todas las frajas de cada avion como argumento
            problema.addConstraint(requiere_spc, [f"A{avion['id']}_{franja}" for franja in range(franjas_horarias)])
    

    # Restricción 4: Tareas tipo 2 antes que tipo 1
    
    def restriccion_orden_tareas(avion_iter, *posiciones):
        min_SPC = avion_iter["t2"]
        contador_t2 = 0
        # Contamos las posiciones en orden de franjas
        for posicion in posiciones:
            if posicion in talleres_spc:
                contador_t2 += 1
            if posicion in talleres_std:

                # Cuando encontramos el primer taller STD 
                # el numero de tareas en SPC tiene que ser mayor o igual que el numero de tareas t2
                if contador_t2 < min_SPC:
                    return False
            return True
          
    # Esta restriccion se llama por avion ya que necesitamos todas las franjas de cada avion en los argumentos
    for avion in aviones:
        if avion['restr']:
            problema.addConstraint(lambda *posiciones,  avion_iter=avion: restriccion_orden_tareas(avion_iter, *posiciones), [f"A{avion['id']}_{franja}" for franja in range(franjas_horarias)])
    
    
    # Restricción 5: Maniobrabilidad
    
    def restriccion_espacio_adyacente(*posiciones):
       
        # Para comprobar los aviones adyacentes restamos las coordenadas
        for posicion1 in posiciones:
            contador_ocupados = 0
            x1, y1 = posicion1
            for posicion2 in posiciones:
                if posicion1 != posicion2:
                    x2, y2 = posicion2
                    
                    diferencia_x =  x1 - x2
                    diferencia_y =  y1 - y2
                
                    diferencia = (diferencia_x, diferencia_y)

                    # Si la resta de esta cordenada esta en diferencia es que esta en una casilla adyacente            
                    if diferencia != (0, 0):
                        if diferencia in [(0, 1), (1, 0), (0, -1), (-1, 0)]:
                            contador_ocupados += 1

            # Si esta en una posicion esquina comparamos el contador con 2
            # si esta en una posicion lateral lo comparamos con 3 y si no con 4
            # ya que son las posibles casillas adyacentes
            max_adyascentes = 4
            dim_x, dim_y = dimensiones
            if x1 == 0 or x1 == dim_x-1:
                max_adyascentes -= 1
            if y1 == 0 or y1 == dim_y-1:
                max_adyascentes -= 1
            
            if contador_ocupados >= max_adyascentes:
                return False
        return True

    # Esta restriccion la realizamos por cada franja ya que necesitamos la posicion de todos los aviones en esa franja
    for franja in range(franjas_horarias):
        problema.addConstraint(restriccion_espacio_adyacente, [f"A{avion['id']}_{franja}" for avion in aviones])
    
    
    # Restricción 6: Separación de JUMBOS
    
    def restriccion_adyacente_JMB(*posiciones):
        # Similar a la restriccion anterior pero solo con JMB y si el contador llega a dos False
        for i in range(len(posiciones)):
            if aviones[i]["tipo"]== "JMB" :
                contador_ocupados = 0
                x1, y1 = posiciones[i]
                for j in range(len(posiciones)):
                    if aviones[i] != aviones[j]:
                        if aviones[j]["tipo"]== "JMB" :
                            x2, y2 = posiciones[j]
                            
                            diferencia_x =  x1 - x2
                            diferencia_y =  y1 - y2
                        
                            diferencia = (diferencia_x, diferencia_y)
                    
                            if diferencia != (0, 0):
                                if diferencia in [(0, 1), (1, 0), (0, -1), (-1, 0)]:
                                    contador_ocupados += 1
                                        
                if contador_ocupados >= 1:
                    return False
        return True

    # Esta restriccion la realizamos por cada franja ya que necesitamos la posicion de todos los aviones en esa franja
    for franja in range(franjas_horarias):
        problema.addConstraint(restriccion_adyacente_JMB, [f"A{avion['id']}_{franja}" for avion in aviones])
    
    
    return problema
    
def main():
    if len(sys.argv) != 2:
        print("Uso correcto: python ASTARRodaje.py <ruta_del_mapa> <valor_extra>")
        sys.exit(1)  # Salir con error

    # Obtener los argumentos
    
    n_franjas, dimensiones, talleres_std, talleres_spc, parkings, aviones = cargar_datos_linea_por_linea(sys.argv[1])
    problema = crear_problema(n_franjas, talleres_std, talleres_spc, parkings, aviones, dimensiones)

    soluciones = problema.getSolutions()

    # Imprimir todas las soluciones
    print(f"Se encontraron {len(soluciones)} soluciones:")
    
    with open(sys.argv[1] + ".csv", 'w', encoding='utf-8') as archivo:
        archivo.write(f"N. Sol: {len(soluciones)}\n")
        for i, solucion in enumerate(soluciones):
            if i > 50000:
                break
            archivo.write(f"Solucion {i}:\n")
            for avion in aviones:
                
                # Datos de los aviones
                restr = "T" if avion["restr"] else "F"
                archivo.write("\t" + str(avion["id"]) + "-" + str(avion["tipo"]) + "-" + restr + "-" + str(avion["t1"]) + "-" + str(avion["t2"]) + ":")
                
                # Soluciones de los aviones
                posiciones_avion = [solucion[f"A{avion['id']}_{franja}"] for franja in range(n_franjas)]
                posiciones_formateadas = ", ".join([
                    f"{'SCP' if pos in talleres_spc else 'STD' if pos in talleres_std else 'PRK'}{pos}"
                    for pos in posiciones_avion])
                archivo.write(f" {posiciones_formateadas}\n")
    
            
    
    

if __name__ == "__main__":
    main()
