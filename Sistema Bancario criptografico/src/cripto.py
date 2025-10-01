import json
import re
from pathlib import Path
import hashlib
import os
import base64
from cryptography.hazmat.primitives.kdf.scrypt import Scrypt
from cryptography.hazmat.primitives import hashes
from cryptography.hazmat.primitives.kdf.pbkdf2 import PBKDF2HMAC
from cryptography.hazmat.primitives.ciphers.aead import ChaCha20Poly1305
from cryptography.hazmat.primitives.asymmetric import rsa
from cryptography.hazmat.primitives import serialization
from cryptography.hazmat.primitives.asymmetric import padding
from cryptography import x509
from cryptography.x509.oid import NameOID






jsonFilesPath = "./Json/"
fileUsuarios = jsonFilesPath + "usuarios.json"
fileCuentas = jsonFilesPath + "cuentas.json"

def derivar(contraseña, salt2):
    if salt2 == None:
        salt2 = os.urandom(16)
    # derive
    kdf = PBKDF2HMAC(
        algorithm=hashes.SHA256(),
        length=32,
        salt=salt2,
        iterations=480000,
    )
    key = kdf.derive(bytes(contraseña, 'utf-8'))
    return key, salt2




def autenticar_encriptar(datos, clave):
    chacha = ChaCha20Poly1305(clave)
    nonce = os.urandom(12)
    ct = chacha.encrypt(nonce, bytes(datos, 'utf-8') , None)
    return ct, nonce

def autenticar_desencriptar(datos_encrip, contraseña, nonce, salt2):
    key, salt2 = derivar(contraseña, salt2)

    chacha = ChaCha20Poly1305(key)
    datos_desencrip = chacha.decrypt(nonce, datos_encrip, None)
    return datos_desencrip
    

def resumen(contraseña):
    salt = os.urandom(16)

    kdf = Scrypt(
        salt=salt,
        length=32,
        n=2**14,    
        r=8,
        p=1,
    )
    key = kdf.derive(bytes(contraseña, 'utf-8'))
    return key, salt

def comparacion_resumen(contraseña, salt, key):
    kdf = Scrypt(
    salt=salt,
    length=32,  
    n=2**14,
    r=8,
    p=1,
    )
    kdf.verify(bytes(contraseña, 'utf-8'), key)
    

def lectura_json(fileStore):
    try:
        with open(fileStore, "r", encoding="utf-8", newline="") as file:
            datalist = json.load(file)
    except FileNotFoundError:
        datalist = []
    except json.JSONDecodeError as ex:
        raise Exception("Problema con el archivo") from ex
        
    return datalist
    


def escritura_json(datalist, fileStore):

    try:
        with open(fileStore, "w", encoding="utf-8", newline="") as file:
            json.dump(datalist, file, indent=2)

    except json.JSONDecodeError as ex:
        raise Exception("Problema con el archivo") from ex

def registro_json(lista):
    
    datalist = lectura_json(fileUsuarios)

    found = False

    for user in datalist:
        if user['nombre_usr'] == lista['nombre_usr']: 
            found = True
            break 

    if not found:
        datalist.append(lista)
        escritura_json(datalist, fileUsuarios)
        return found       
    else:
        print("Usuario ya registrado")
        return found


def crear_cuenta(nombre_usr, key, firma, mensaje):
    cantidad, nonce_cantidad = autenticar_encriptar("0", key)

    cuenta = {"nombre_usr": nombre_usr, "cantidad": base64.b64encode(cantidad).decode('utf-8'), "nonce_cantidad": base64.b64encode(nonce_cantidad).decode('utf-8'), 
              "firma": base64.b64encode(firma).decode('utf-8'), "mensaje": mensaje}

    datalist = lectura_json(fileCuentas)
    datalist.append(cuenta)
    escritura_json(datalist, fileCuentas)

def validar_dni(dni):
    """Comprobamos que el formato es 8 números y una letra"""
    if len(dni) != 9:
        print("El DNI debe ser de 9 caracteres")
        return False

    for i in range(9):
        if i < 8:
            if dni[i] not in "0123456789":
                print("Los primeros 8 caracteres del DNI deben ser números")
                return False
        elif i == 8:
            if dni[i] not in "ABCDEFGHIJKLMNOPQRSTUVWXYZ":
                print("El último carácter del DNI debe ser una letra mayúscula")
                return False
    return True

def validar_nombreusr(usr):
    if len(usr) < 3:
        print("El nombre de usuario tiene que tener al menos tres letras")
        return False
    return True

def validar_contraseña(contraseña):
    tiene_mayuscula = False
    contador_numeros = 0
    if len(contraseña) < 5:
        print("La contraseña debe tener 5 caracteres como minimo")
        return False
    for letra in contraseña:
        if letra.isupper():
            tiene_mayuscula = True
        if letra.isdigit():
            contador_numeros += 1
    if tiene_mayuscula == False:
        print("La contraseña debe de tener al menos una mayuscula")
        return False
    if contador_numeros < 2:
        print("La contraseña debe de tener al menos dos numeros")
        return False
    return True

def firmar(private_key, mensaje_bytes):
    firma = private_key.sign(
                mensaje_bytes,
                padding.PSS(
                    mgf=padding.MGF1(hashes.SHA256()),
                    salt_length=padding.PSS.MAX_LENGTH
                ),
                hashes.SHA256()
            )
    return firma

def verificar_firma(public_key, firma, mensaje):
    public_key.verify(
            firma,
            mensaje,
            padding.PSS(
                mgf=padding.MGF1(hashes.SHA256()),
                salt_length=padding.PSS.MAX_LENGTH
            ),
            hashes.SHA256()
        )

def verificar_certificado(public_key, cert):
    public_key.verify(
        cert.signature,
        cert.tbs_certificate_bytes,
        padding.PKCS1v15(),  
        cert.signature_hash_algorithm)
    


def registrarse():
    nombre = input("Introduzca su nombre: ")
    apellido1 = input("Introduce tu primer apellido: ")
    apellido2 = input("Introduce tu segundo apellido: ")
    direccion = input("Introduce tu direccion: ")
    puerta = input("Introduce tu puerta: ")
    zipcode = input("Introduce tu codigo postal: ")
    dni = input("Introduce tu DNI: ")
    nombre_usr = input("Introduzca su nombre de usuario: ")
    contraseña = input("Introduzca su contraseña: ")

    if not validar_dni(dni):
        print("DNI incorrecto")
        registrarse()
        return
    if not validar_nombreusr(nombre_usr):
        print("Nombre de usuario incorrecto ")
        registrarse()
        return
    if not validar_contraseña(contraseña):
        print("Contraseña incorrecta")
        registrarse()
        return
    if not puerta.isdigit():
        print("La puerta tiene que ser un numero")
        registrarse()
        return

    key, salt2 = derivar(contraseña, None)

    contraseña_resumen, salt1 = resumen(contraseña)

    lista_datos = [nombre, apellido1, apellido2, direccion, puerta, zipcode, dni]
    lista_nonce = []

    for i in range(len(lista_datos)):
        dato, nonce = autenticar_encriptar(lista_datos[i], key)
        lista_datos[i] = dato
        lista_nonce.append(nonce)
    
    #Genero claves asimetricas
    private_key = rsa.generate_private_key(public_exponent=65537, key_size=2048)

    #Serializo ambas para guardarlas
    pem_private = private_key.private_bytes(
        encoding=serialization.Encoding.PEM,
        format=serialization.PrivateFormat.PKCS8,
        encryption_algorithm=serialization.BestAvailableEncryption(bytes(contraseña, 'utf-8'))
    ).decode('utf-8')

    #Realizamos la solicitud CSR
    subject = x509.Name([
        x509.NameAttribute(NameOID.COMMON_NAME, nombre_usr),
        x509.NameAttribute(NameOID.ORGANIZATION_NAME, "UC3M"),
        x509.NameAttribute(NameOID.COUNTRY_NAME, "ES"),
        x509.NameAttribute(NameOID.STATE_OR_PROVINCE_NAME, "MADRID"),
        x509.NameAttribute(NameOID.LOCALITY_NAME, "MADRID"),
    ])
    csr = x509.CertificateSigningRequestBuilder().subject_name(subject).sign(
        private_key,
        hashes.SHA256()
    )
    csr_pem = csr.public_bytes(serialization.Encoding.PEM)

    Path_solicitudes = f"./AC1/solicitudes/{nombre_usr}_csr.pem"


    #Escribimos la solicitud en la carpeta solicitudes
    with open(Path_solicitudes , "wb") as csr_file:
        csr_file.write(csr_pem)


    diccionario_usr = {"nombre": base64.b64encode(lista_datos[0]).decode('utf-8'), "nonce_nombre":base64.b64encode(lista_nonce[0]).decode('utf-8'), 
                 "apellido1": base64.b64encode(lista_datos[1]).decode('utf-8'), "nonce_apellido1":base64.b64encode(lista_nonce[1]).decode('utf-8'),
                 "apellido2": base64.b64encode(lista_datos[2]).decode('utf-8'), "nonce_apellido2":base64.b64encode(lista_nonce[2]).decode('utf-8'),
                 "direccion": base64.b64encode(lista_datos[3]).decode('utf-8'), "nonce_direccion":base64.b64encode(lista_nonce[3]).decode('utf-8'),
                 "puerta": base64.b64encode(lista_datos[4]).decode('utf-8'), "nonce_puerta":base64.b64encode(lista_nonce[4]).decode('utf-8'),
                 "zipcode": base64.b64encode(lista_datos[5]).decode('utf-8'), "nonce_zipcode":base64.b64encode(lista_nonce[5]).decode('utf-8'),
                 "dni": base64.b64encode(lista_datos[6]).decode('utf-8'), "nonce_dni":base64.b64encode(lista_nonce[6]).decode('utf-8'),
                 "nombre_usr": nombre_usr,
                 "contrasena": base64.b64encode(contraseña_resumen).decode('utf-8'),
                 "salt1": base64.b64encode(salt1).decode('utf-8'), "salt2": base64.b64encode(salt2).decode('utf-8'),
                 "private_key": pem_private}
    
    
    
    if not registro_json(diccionario_usr):
        mensaje = "Cuenta_nueva"
        mensaje_bytes = mensaje.encode('utf-8') 
        firma = firmar(private_key, mensaje_bytes)

        crear_cuenta(nombre_usr, key, firma, mensaje)
        print("Usuario registrado correctamente")

    
def iniciar_sesion():
    print("Inicio de sesion")
    nombre_usr = input("Introduzca su nombre de usuario: ")
    contraseña = input("Introduzca su contraseña: ")

    datalist = lectura_json(fileUsuarios)
    for user in datalist:

        if user["nombre_usr"] == nombre_usr:
            salt1 = base64.b64decode(user["salt1"])
            resumen_con = base64.b64decode(user["contrasena"])
            

            try:
                comparacion_resumen(contraseña, salt1, resumen_con)
            except:
                print("La contraseña es incorrecta")
                iniciar_sesion()
                return

            print("Inicio de sesión correcto")
            
            # Meter y sacar dinero
            print("¿Que operación quieres realizar?")
            print("1. Ingresar dinero")
            print("2. Retirar dinero")
            

            opcion2 = input("Elige una opción: ")
            
            no_elegido= 0

            while no_elegido == 0 :  
                
                if opcion2 == "1" or opcion2== "2":
                    
                    cantidad = int(input("Seleccione una cantidad: "))
                    salt2 = base64.b64decode(user["salt2"])
                    accion(opcion2, nombre_usr, cantidad, contraseña, salt2)
                    no_elegido = 1


                else:
                    opcion2 = input("Elija una opción correcta: ")
            return
        
    print("Usuario no registrado")
    registrarse()

def accion(opcion, nombre_usr, cantidad, contraseña, salt2):
    datalist = lectura_json(fileCuentas)
    usuarios = lectura_json(fileUsuarios)

    cuanta_si = False

    for cuenta in datalist:

        if cuenta['nombre_usr'] == nombre_usr:  
            cuanta_si = True
            Path_cert = f"./Certificados/cert_{nombre_usr}.pem"

            #Load de la prublic_key     
            with open(Path_cert, "rb") as cert_file:
                cert_data = cert_file.read()

            cert = x509.load_pem_x509_certificate(cert_data)

            public_key_cert = cert.public_key()

            #Verificar la firma del mensaje
            try:
                verificar_firma(public_key_cert, base64.b64decode(cuenta["firma"]), cuenta["mensaje"].encode('utf-8'))
            except:
                print("Firma de mensaje incorrecta")

            #Verificar la firma del cert
            Path_ac1_cert = "./AC1/ac1cert.pem"

            with open(Path_ac1_cert, "rb") as cert_file:
                ac1_cert_data = cert_file.read()

            ac1_cert = x509.load_pem_x509_certificate(ac1_cert_data)

            public_key_ac1_cert = ac1_cert.public_key()

            try:
                verificar_certificado(public_key_ac1_cert, cert)
            except:
                print("Firma de cert incorrecta")

            
            #Verificacion de AC1_cert
            try:
                verificar_certificado(public_key_ac1_cert, ac1_cert)
            except:
                print("Firma de ac1_cert incorrecta")


            cantidad_guardada = base64.b64decode(cuenta["cantidad"]) 
            nonce_cantidad_guardada = base64.b64decode(cuenta["nonce_cantidad"]) 
            cantidad_guardada_desencrip = autenticar_desencriptar(cantidad_guardada, contraseña, nonce_cantidad_guardada, salt2)
            cantidad_guardada_desencrip = int(cantidad_guardada_desencrip)

            if opcion == "1":                         #Ingresar 
                
                cantidad_guardada_desencrip += cantidad
                operacion = "Ingresar"
                
            else:                                   #Retirar
                cantidad_guardada_desencrip -= cantidad
                operacion = "Retirar"

            # Mensaje firma
            mensaje = f"{operacion}:{nombre_usr}:{cantidad}:{cantidad_guardada_desencrip}"
            mensaje_bytes = mensaje.encode('utf-8')

            #Cargamos la private_key para firmar
            for usuario in usuarios:
                if usuario["nombre_usr"] == nombre_usr:
                    private_key = serialization.load_pem_private_key(
                        usuario["private_key"].encode('utf-8'),
                        password=bytes(contraseña, 'utf-8') 
                    )

                    break
            else:
                raise ValueError("Clave privada del usuario no encontrada.")
            
            firma = firmar(private_key, mensaje_bytes)

            key, salt2 = derivar(contraseña, salt2)
            cantidad_encript, nuevo_nonce = autenticar_encriptar(str(cantidad_guardada_desencrip), key)
            cuenta["cantidad"] =  base64.b64encode(cantidad_encript).decode('utf-8')
            cuenta["nonce_cantidad"] =  base64.b64encode(nuevo_nonce).decode('utf-8')
            cuenta["firma"] = base64.b64encode(firma).decode('utf-8')
            cuenta["mensaje"] = mensaje

            break 

    if not cuanta_si:
        print("No tienes cuenta")
        iniciar_sesion()
            
    escritura_json(datalist, fileCuentas)



# Registrarse e inicio de sesion
print("Que desea hacer:")
print("1. Registrarte")
print("2. Iniciar sesion")

opcion1 = input("Elige una opción: ")
no_bienvenido = 0

while no_bienvenido == 0 :  
    
    if opcion1 == "1":
        registrarse()
        no_bienvenido = 1
        iniciar_sesion()
        

    elif opcion1 == "2":
        iniciar_sesion()
        no_bienvenido = 1
        
    else:
        opcion1 = input("Elija una opción correcta: ")











