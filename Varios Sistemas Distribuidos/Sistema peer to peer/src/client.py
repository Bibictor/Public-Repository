from enum import Enum
import argparse
import socket
import threading
import os
import sys
import requests

class client:

    # ******************** TYPES *********************
    # *
    # * @brief Return codes for the protocol methods
    class RC(Enum):
        OK = 0
        ERROR = 1
        USER_ERROR = 2

    # ****************** ATTRIBUTES ******************
    _server = None
    _port = -1
    _server_socket = None  # Socket para escuchar peticiones de otros clientes
    _server_thread = None  # Hilo para manejar peticiones de otros clientes
    _listen_port = -1      # Puerto en el que escucha el cliente
    _running = False       # Flag para controlar la ejecución del hilo servidor
    _connected_user = None # Variable para rastrear el usuario conectado en esta terminal

    # ******************** METHODS *******************

    @staticmethod
    def _send_message(sock, message):
        """Envía un mensaje terminado en \0"""
        try:
            sock.sendall(message.encode('utf-8') + b'\0')
            return True
        except Exception as e:
            print(f"Error enviando mensaje: {e}")
            return False

    @staticmethod
    def _receive_message(sock):
        """Recibe un mensaje terminado en \0"""
        buffer = bytearray()
        try:
            while True:
                chunk = sock.recv(1)
                if not chunk:
                    return None
                if chunk == b'\0':
                    break
                buffer.extend(chunk)
            return buffer.decode('utf-8')
        except Exception as e:
            print(f"Error recibiendo mensaje: {e}")
            return None

    @staticmethod
    def _create_connection():
        """Crea una conexión al servidor"""
        try:
            sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            sock.connect((client._server, client._port))
            return sock
        except Exception as e:
            print(f"Error creando conexión: {e}")
            return None

    @staticmethod 
    def get_timestamp():
        """Gets current timestamp from web service"""
        try:
            response = requests.get('http://localhost:8000/time')
            if response.status_code == 200:
                return response.json()['timestamp']
            return None
        except Exception as e:
            print(f"Error getting timestamp: {e}")
            return None

    @staticmethod
    def _send_command_with_timestamp(sock, command):
        """Sends a command with timestamp"""
        timestamp = client.get_timestamp()
        if timestamp is None:
            return False
            
        # Send command and timestamp
        if not client._send_message(sock, command):
            return False
        if not client._send_message(sock, timestamp):
            return False
            
        return True

    @staticmethod
    def _handle_file_request(client_socket, client_address):
        """Maneja las solicitudes de archivos de otros clientes"""
        try:
            # Recibimos el comando
            command = client._receive_message(client_socket)
            if command != "GET FILE":
                client_socket.sendall(b'\2')  # Código de error
                return

            # Recibimos el nombre del archivo solicitado
            filename = client._receive_message(client_socket)
            
            # Verificar si el archivo existe localmente
            if not os.path.exists(filename):
                client_socket.sendall(b'\1')  # Archivo no existe
                return
            
            try:
                # Enviar código de éxito
                client_socket.sendall(b'\0')
                
                # Enviar contenido del archivo en bloques
                with open(filename, 'rb') as f:
                    while True:
                        data = f.read(1024)
                        if not data:
                            break
                        client_socket.sendall(data)
                
            except Exception as e:
                print(f"Error enviando archivo: {e}")
                
        except Exception as e:
            print(f"Error atendiendo petición: {e}")
        finally:
            client_socket.close()

    @staticmethod
    def _server_thread_function():
        """Función principal del hilo servidor que atiende peticiones de ficheros"""
        while client._running:
            try:
                client_socket, client_address = client._server_socket.accept()
                # Crear un nuevo hilo para manejar la solicitud
                thread = threading.Thread(target=client._handle_file_request, 
                                          args=(client_socket, client_address))
                thread.daemon = True
                thread.start()
            except Exception as e:
                if client._running:  # Solo mostrar error si aún estamos en ejecución
                    print(f"Error en hilo servidor: {e}")

    @staticmethod
    def register(user):
        """Registra un usuario en el sistema"""
        sock = client._create_connection()
        if not sock:
            return client.RC.ERROR
        
        try:
            # Send command with timestamp
            if not client._send_command_with_timestamp(sock, "REGISTER"):
                return client.RC.ERROR
                
            # Enviar nombre de usuario
            client._send_message(sock, user)
            
            # Recibir resultado
            result = sock.recv(1)
            if not result:
                return client.RC.ERROR
            
            code = result[0]
            if code == 0:
                print("REGISTER OK")
                return client.RC.OK
            elif code == 1:
                print("USERNAME IN USE")
                return client.RC.USER_ERROR
            else:
                print("REGISTER FAIL")
                return client.RC.ERROR
                
        except Exception as e:
            print(f"Exception during register: {e}")
            return client.RC.ERROR
        finally:
            sock.close()

    @staticmethod
    def unregister(user):
        """Da de baja a un usuario del sistema"""
        sock = client._create_connection()
        if not sock:
            print("UNREGISTER FAIL")
            return client.RC.ERROR
        
        try:
            # Send command with timestamp
            if not client._send_command_with_timestamp(sock, "UNREGISTER"):
                return client.RC.ERROR
                
            # Enviar nombre de usuario
            client._send_message(sock, user)
            
            # Recibir resultado
            result = sock.recv(1)
            if not result:
                print("UNREGISTER FAIL")
                return client.RC.ERROR
            
            code = result[0]
            if code == 0:
                print("UNREGISTER OK")
                return client.RC.OK
            elif code == 1:
                print("USER DOES NOT EXIST")
                return client.RC.USER_ERROR
            else:
                print("UNREGISTER FAIL")
                return client.RC.ERROR
                
        except Exception as e:
            print(f"Exception during unregister: {e}")
            print("UNREGISTER FAIL")
            return client.RC.ERROR
        finally:
            sock.close()

    @staticmethod 
    def connect(user):
        """Conecta un usuario al sistema"""
        
        # Si ya hay un usuario conectado en esta terminal
        if client._connected_user is not None:
            print("USER ALREADY CONNECTED")
            return client.RC.USER_ERROR
        
        # Si ya hay un hilo servidor y un socket, desconectar primero
        if client._server_socket is not None:
            client.disconnect(user)
        
        # Buscar un puerto disponible
        client._listen_port = client._find_available_port()
        if client._listen_port == -1:
            print("CONNECT FAIL")
            return client.RC.ERROR
        
        # Crear socket servidor y ponerlo a escuchar
        try:
            client._server_socket = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            client._server_socket.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
            client._server_socket.bind(('', client._listen_port))
            client._server_socket.listen(5)
        except Exception as e:
            print(f"Error creando socket servidor: {e}")
            print("CONNECT FAIL")
            return client.RC.ERROR
        
        # Crear y lanzar el hilo servidor
        client._running = True
        client._server_thread = threading.Thread(target=client._server_thread_function)
        client._server_thread.daemon = True
        client._server_thread.start()
        
        # Conectar con el servidor
        sock = client._create_connection()
        if not sock:
            client._cleanup_server()
            print("CONNECT FAIL")
            return client.RC.ERROR
        
        try:
            # Send command with timestamp
            if not client._send_command_with_timestamp(sock, "CONNECT"):
                client._cleanup_server()
                print("CONNECT FAIL")
                return client.RC.ERROR
                
            # Enviar nombre de usuario y puerto
            client._send_message(sock, user)
            client._send_message(sock, str(client._listen_port))
            
            # Recibir resultado
            result = sock.recv(1)
            if not result:
                client._cleanup_server()
                print("CONNECT FAIL")
                return client.RC.ERROR
            
            code = result[0]
            if code == 0:
                print("CONNECT OK")
                client._connected_user = user  # Guardar el usuario conectado
                return client.RC.OK
            elif code == 1:
                client._cleanup_server()
                print("CONNECT FAIL, USER DOES NOT EXIST")
                return client.RC.USER_ERROR
            elif code == 2:
                client._cleanup_server()
                print("USER ALREADY CONNECTED") # Cambiar este mensaje
                return client.RC.USER_ERROR
            else:
                client._cleanup_server()
                print("CONNECT FAIL")
                return client.RC.ERROR
                
        except Exception as e:
            print(f"Exception during connect: {e}")
            client._cleanup_server()
            print("CONNECT FAIL")
            return client.RC.ERROR
        finally:
            sock.close()

    @staticmethod
    def _find_available_port():
        """Encuentra un puerto disponible para el servidor del cliente"""
        try:
            s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            s.bind(('', 0))  # Pedir al sistema un puerto libre
            port = s.getsockname()[1]
            s.close()
            return port
        except Exception as e:
            print(f"Error encontrando puerto: {e}")
            return -1

    @staticmethod
    def _cleanup_server():
        """Limpia recursos del servidor"""
        client._running = False
        if client._server_socket:
            try:
                client._server_socket.close()
            except:
                pass
            client._server_socket = None
        
        if client._server_thread:
            try:
                # Intentar una conexión a nosotros mismos para desbloquear accept()
                try:
                    s = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
                    s.connect(('localhost', client._listen_port))
                    s.close()
                except:
                    pass
                
                client._server_thread.join(1)  # Esperar 1 segundo max
            except:
                pass
            
            client._server_thread = None
        
        client._listen_port = -1

    @staticmethod
    def disconnect(user):
        """Desconecta un usuario del sistema"""
        # Verificar que el usuario a desconectar es el que está conectado en esta terminal
        if client._connected_user != user:
            print("DISCONNECT FAIL")
            return client.RC.USER_ERROR
        
        # Desconectar en el servidor
        sock = client._create_connection()
        result_code = client.RC.ERROR
        
        if sock:
            try:
                # Send command with timestamp
                if not client._send_command_with_timestamp(sock, "DISCONNECT"):
                    return client.RC.ERROR
                    
                # Enviar nombre de usuario
                client._send_message(sock, user)
                
                # Recibir resultado
                result = sock.recv(1)
                if result:
                    code = result[0]
                    if code == 0:
                        print("DISCONNECT OK")
                        client._connected_user = None  # Limpiar el usuario conectado
                        result_code = client.RC.OK
                    elif code == 1:
                        print("DISCONNECT FAIL, USER DOES NOT EXIST")
                        result_code = client.RC.USER_ERROR
                    elif code == 2:
                        print("DISCONNECT FAIL, USER NOT CONNECTED")
                        result_code = client.RC.USER_ERROR
                    else:
                        print("DISCONNECT FAIL")
                        result_code = client.RC.ERROR
                else:
                    print("DISCONNECT FAIL")
                    result_code = client.RC.ERROR
            except Exception as e:
                print(f"Exception during disconnect: {e}")
                print("DISCONNECT FAIL")
                result_code = client.RC.ERROR
            finally:
                sock.close()
        else:
            print("DISCONNECT FAIL")
        
        # Limpiar recursos del servidor local independientemente del resultado
        client._cleanup_server()
        
        return result_code

    @staticmethod 
    def publish(fileName, description):
        """Publica un archivo en el sistema"""

        # Verificar que el archivo existe localmente
        if not os.path.isfile(fileName):
            print("PUBLISH FAIL, FILE DOES NOT EXIST")
            return client.RC.ERROR

        # 1. Conectar al servidor
        sock = client._create_connection()
        if not sock:
            print("PUBLISH FAIL") 
            return client.RC.ERROR

        try:
            # Send command with timestamp
            if not client._send_command_with_timestamp(sock, "PUBLISH"):
                return client.RC.ERROR
                
            # Enviar el nombre del usuario conectado
            if client._connected_user is None:
                print("PUBLISH FAIL, USER NOT CONNECTED")
                return client.RC.USER_ERROR
            client._send_message(sock, client._connected_user)
            
            # 3. Enviar solo el nombre del archivo, no el path completo
            basename = os.path.basename(fileName)
            client._send_message(sock, basename)
            
            # 4. Enviar descripción
            client._send_message(sock, description)
            
            # 6. Recibir byte de resultado
            result = sock.recv(1)
            if not result:
                print("PUBLISH FAIL")
                return client.RC.ERROR
            
            # Interpretar resultado según el protocolo
            code = result[0]
            if code == 0:
                print("PUBLISH OK")
                return client.RC.OK
            elif code == 1:
                print("PUBLISH FAIL, USER DOES NOT EXIST")
                return client.RC.USER_ERROR
            elif code == 2: 
                print("PUBLISH FAIL, USER NOT CONNECTED")
                return client.RC.USER_ERROR
            elif code == 3:
                print("PUBLISH FAIL, CONTENT ALREADY PUBLISHED")
                return client.RC.USER_ERROR
            else:
                print("PUBLISH FAIL")
                return client.RC.ERROR
                
        except Exception as e:
            print(f"Exception during publish: {e}")
            print("PUBLISH FAIL")
            return client.RC.ERROR
        finally:
            # 7. Cerrar conexión
            sock.close()

    @staticmethod
    def delete(fileName):
        """Elimina un archivo del sistema"""
        # Verificar que hay un usuario conectado
        if client._connected_user is None:
            print("DELETE FAIL, USER NOT CONNECTED")
            return client.RC.USER_ERROR

        sock = client._create_connection()
        if not sock:
            print("DELETE FAIL")
            return client.RC.ERROR
        
        try:
            # Send command with timestamp
            if not client._send_command_with_timestamp(sock, "DELETE"):
                return client.RC.ERROR
                
            # Enviar nombre de usuario y nombre de archivo
            client._send_message(sock, client._connected_user)  # Añadir el usuario conectado
            client._send_message(sock, fileName)
            
            # Recibir resultado
            result = sock.recv(1)
            if not result:
                print("DELETE FAIL")
                return client.RC.ERROR
            
            code = result[0]
            if code == 0:
                print("DELETE OK")
                return client.RC.OK
            elif code == 1:
                print("DELETE FAIL, USER DOES NOT EXIST")
                return client.RC.USER_ERROR 
            elif code == 2:
                print("DELETE FAIL, USER NOT CONNECTED")
                return client.RC.USER_ERROR
            elif code == 3:
                print("DELETE FAIL, CONTENT NOT PUBLISHED")
                return client.RC.USER_ERROR
            else:
                print("DELETE FAIL")
                return client.RC.ERROR
                
        except Exception as e:
            print(f"Exception during delete: {e}")
            print("DELETE FAIL") 
            return client.RC.ERROR
        finally:
            sock.close()

    @staticmethod
    def listusers():
        """Lista los usuarios conectados al sistema"""
        if client._connected_user is None:
            print("LIST_USERS FAIL, USER NOT CONNECTED")
            return client.RC.USER_ERROR
            
        sock = client._create_connection()
        if not sock:
            print("LIST_USERS FAIL")
            return client.RC.ERROR
        
        try:
            # Send command with timestamp
            if not client._send_command_with_timestamp(sock, "LIST USERS"):
                return client.RC.ERROR
                
            # Enviar nombre del usuario que realiza la operación
            client._send_message(sock, client._connected_user)
            
            # Recibir resultado
            result = sock.recv(1)
            if not result:
                print("LIST_USERS FAIL")
                return client.RC.ERROR
            
            code = result[0]
            if code == 0:
                # Recibir número de usuarios conectados
                num_users_str = client._receive_message(sock)
                if num_users_str is None:
                    print("LIST_USERS FAIL")
                    return client.RC.ERROR
                
                try:
                    num_users = int(num_users_str)
                    print("LIST_USERS OK")
                    
                    # Recibir y mostrar información de cada usuario
                    for _ in range(num_users):
                        username = client._receive_message(sock)
                        ip = client._receive_message(sock)
                        port = client._receive_message(sock)
                        
                        if username is None or ip is None or port is None:
                            print("LIST_USERS FAIL")
                            return client.RC.ERROR
                        
                        print(f"{username} {ip} {port}")
                    
                    return client.RC.OK
                    
                except ValueError:
                    print("LIST_USERS FAIL")
                    return client.RC.ERROR
                
            elif code == 1:
                print("LIST_USERS FAIL, USER DOES NOT EXIST")
                return client.RC.USER_ERROR
            elif code == 2:
                print("LIST_USERS FAIL, USER NOT CONNECTED") 
                return client.RC.USER_ERROR
            else:
                print("LIST_USERS FAIL")
                return client.RC.ERROR
                
        except Exception as e:
            print(f"Exception during listusers: {e}")
            print("LIST_USERS FAIL")
            return client.RC.ERROR
        finally:
            sock.close()

    @staticmethod
    def listcontent(user):
        """Lista el contenido publicado por un usuario"""
        if client._connected_user is None:
            print("LIST_CONTENT FAIL, USER NOT CONNECTED")
            return client.RC.USER_ERROR
            
        sock = client._create_connection()
        if not sock:
            print("LIST_CONTENT FAIL")
            return client.RC.ERROR
        
        try:
            # Send command with timestamp
            if not client._send_command_with_timestamp(sock, "LIST CONTENT"):
                return client.RC.ERROR
                
            client._send_message(sock, client._connected_user)
            client._send_message(sock, user)
            
            result = sock.recv(1)
            if not result:
                print("LIST_CONTENT FAIL")
                return client.RC.ERROR
            
            code = result[0]
            if code == 0:
                num_files_str = client._receive_message(sock)
                if num_files_str is None:
                    print("LIST_CONTENT FAIL")
                    return client.RC.ERROR
                
                try:
                    num_files = int(num_files_str)
                    print("LIST_CONTENT OK")
                    print(num_files)  # Print number of files
                    
                    for _ in range(num_files):
                        file_info = client._receive_message(sock)
                        if file_info is None:
                            print("LIST_CONTENT FAIL")
                            return client.RC.ERROR
                        print(file_info)  # Print filename and description
                    
                    return client.RC.OK
                    
                except ValueError:
                    print("LIST_CONTENT FAIL")
                    return client.RC.ERROR
                
            elif code == 1:
                print("LIST_CONTENT FAIL, USER DOES NOT EXIST")
                return client.RC.USER_ERROR
            elif code == 2:
                print("LIST_CONTENT FAIL, USER NOT CONNECTED")
                return client.RC.USER_ERROR
            elif code == 3:
                print("LIST_CONTENT FAIL, REMOTE USER DOES NOT EXIST")
                return client.RC.USER_ERROR
            else:
                print("LIST_CONTENT FAIL")
                return client.RC.ERROR
                
        except Exception as e:
            print(f"Exception during listcontent: {e}")
            print("LIST_CONTENT FAIL")
            return client.RC.ERROR
        finally:
            sock.close()

    @staticmethod
    def getfile(user, remote_FileName, local_FileName):
        """Descarga un archivo de otro usuario"""
        # Verificamos que estamos conectados
        if client._connected_user is None:
            print("GET_FILE FAIL")
            return client.RC.USER_ERROR

        # Obtenemos IP y puerto del usuario remoto llamando a LIST USERS
        sock = client._create_connection()
        if not sock:
            print("GET_FILE FAIL")
            return client.RC.ERROR
        
        try:
            # Send command with timestamp
            if not client._send_command_with_timestamp(sock, "LIST USERS"):
                return client.RC.ERROR
                
            client._send_message(sock, client._connected_user)
            
            result = sock.recv(1)
            if not result or result[0] != 0:
                print("GET_FILE FAIL") 
                return client.RC.ERROR
            
            # Buscamos IP y puerto del usuario remoto
            remote_ip = None
            remote_port = None
            
            num_users = int(client._receive_message(sock))
            for _ in range(num_users):
                username = client._receive_message(sock)
                ip = client._receive_message(sock)
                port = client._receive_message(sock)
                
                if username == user:
                    remote_ip = ip
                    remote_port = int(port)
                    break
                    
        except Exception as e:
            print("GET_FILE FAIL")
            return client.RC.ERROR
        finally:
            sock.close()

        if not remote_ip or not remote_port:
            print("GET_FILE FAIL")
            return client.RC.ERROR

        # Conectamos con el cliente remoto
        try:
            remote_sock = socket.socket(socket.AF_INET, socket.SOCK_STREAM)
            remote_sock.connect((remote_ip, remote_port))
            
            # Enviamos el comando y nombre del archivo
            client._send_message(remote_sock, "GET FILE")
            client._send_message(remote_sock, remote_FileName)
            
            # Recibimos código de respuesta
            result = remote_sock.recv(1)
            if not result:
                print("GET_FILE FAIL")
                return client.RC.ERROR

            code = result[0]
            if code == 0:
                # Creamos archivo local
                try:
                    with open(local_FileName, 'wb') as f:
                        # Recibimos contenido en bloques de 1024 bytes
                        while True:
                            data = remote_sock.recv(1024)
                            if not data:
                                break
                            f.write(data)

                    print("GET_FILE OK")
                    return client.RC.OK

                # Si erroren write, borramos el archivo creado
                except Exception as e:
                    try:
                        os.remove(local_FileName)
                    except:
                        pass
                    print("GET_FILE FAIL")
                    return client.RC.ERROR

            elif code == 1:
                print("GET_FILE FAIL, FILE NOT EXIST")
                return client.RC.USER_ERROR
            else:
                print("GET_FILE FAIL")
                return client.RC.ERROR

        except Exception as e:
            print("GET_FILE FAIL")
            return client.RC.ERROR
        finally:
            try:
                remote_sock.close()
            except:
                pass



    # *
    # **
    # * @brief Command interpreter for the client. It calls the protocol functions.
    @staticmethod
    def shell():

        while (True):
            try:
                command = input("c> ")
                line = command.split(" ")
                if (len(line) > 0):

                    line[0] = line[0].upper()

                    if (line[0]=="REGISTER"):
                        if (len(line) == 2):
                            client.register(line[1])
                        else:
                            print("Syntax error. Usage: REGISTER <userName>")

                    elif(line[0]=="UNREGISTER"):
                        if (len(line) == 2):
                            client.unregister(line[1])
                        else:
                            print("Syntax error. Usage: UNREGISTER <userName>")

                    elif(line[0]=="CONNECT"):
                        if (len(line) == 2):
                            client.connect(line[1])
                        else:
                            print("Syntax error. Usage: CONNECT <userName>")
                    
                    elif(line[0]=="PUBLISH"):
                        if (len(line) >= 3):
                            #  Remove first two words
                            description = ' '.join(line[2:])
                            client.publish(line[1], description)
                        else:
                            print("Syntax error. Usage: PUBLISH <fileName> <description>")

                    elif(line[0]=="DELETE"):
                        if (len(line) == 2):
                            client.delete(line[1])
                        else:
                            print("Syntax error. Usage: DELETE <fileName>")

                    elif(line[0]=="LIST_USERS"):
                        if (len(line) == 1):
                            client.listusers()
                        else:
                            print("Syntax error. Use: LIST_USERS")

                    elif(line[0]=="LIST_CONTENT"):
                        if (len(line) == 2):
                            client.listcontent(line[1])
                        else:
                            print("Syntax error. Usage: LIST_CONTENT <userName>")

                    elif(line[0]=="DISCONNECT"):
                        if (len(line) == 2):
                            client.disconnect(line[1])
                        else:
                            print("Syntax error. Usage: DISCONNECT <userName>")

                    elif(line[0]=="GET_FILE"):
                        if (len(line) == 4):
                            client.getfile(line[1], line[2], line[3])
                        else:
                            print("Syntax error. Usage: GET_FILE <userName> <remote_fileName> <local_fileName>")

                    elif(line[0]=="QUIT"):
                        if (len(line) == 1):
                            break
                        else:
                            print("Syntax error. Use: QUIT")
                    else:
                        print("Error: command " + line[0] + " not valid.")
            except Exception as e:
                print("Exception: " + str(e))

    # *
    # * @brief Prints program usage
    @staticmethod
    def usage():
        print("Usage: python3 client.py -s <server> -p <port>")


    # *
    # * @brief Parses program execution arguments
    @staticmethod
    def parseArguments(argv):
        parser = argparse.ArgumentParser()
        parser.add_argument('-s', type=str, required=True, help='Server IP')
        parser.add_argument('-p', type=int, required=True, help='Server Port')
        args = parser.parse_args()

        if (args.s is None):
            parser.error("Usage: python3 client.py -s <server> -p <port>")
            return False

        if ((args.p < 1024) or (args.p > 65535)):
            parser.error("Error: Port must be in the range 1024 <= port <= 65535");
            return False;
        
        client._server = args.s
        client._port = args.p

        return True


    # ******************** MAIN *********************
    @staticmethod
    def main(argv):
        if (not client.parseArguments(argv)):
            client.usage()
            return

        client.shell()
        print("+++ FINISHED +++")
    

if __name__=="__main__":
    client.main(sys.argv)