let usuario =  localStorage.getItem("Usuario_iniciado");
if (usuario == null){
    usuario = "None";
    localStorage.setItem("Usuario_iniciado", usuario);
}

if (usuario != "None"){
    let data_storage = getUserData(usuario);
    if( data_storage.tipo == "Adulto"){
        document.getElementById("perfil_adulto").style.display = "flex";
    }
    else{
        document.getElementById("perfil_niño").style.display = "flex";
    }
  

    let botones = document.getElementsByClassName("boton");
    for (let i = 0; i < botones.length; i++) {
        botones[i].style.display = "none";
    }
    localStorage.setItem("Usuario_iniciado", data_storage.name);   //Guardamos el usuario que esta iniciado sesion en este momento
}

const intervalo = setInterval(actualizarContador, 1000); //Intervalo creado para el contador, cada 1000 milisec

function recogerDatos(formulario){
    //Recibe como parametro formulario ya que tenemos dos diferentes y se necesita saber de cual viene.
    //Comprobaciones de los datos, si alguno esta mal ponemos correcto a false
    let correcto = true;
    //Nobre de usuario con mas de 3 letras
    let user = document.forms[formulario]["Nombre"].value;
    if (user.length < 3){
        alert("El nombre tiene que tener mas de 3 caracteres");
        correcto = false;
    }
    //Contraseña1 de longitud mayor a 12
    let contraseña1 = document.forms[formulario]["Contraseña1"].value;
    if (contraseña1.length < 12){
        alert("La contraseña debe tener 12 caracteres como mínimo");
        correcto = false;
    }
    //Contraseña1 tiene que tener 2 numeros, un caracter especial, una mayuscula y una minuscula. Usamos expresiones regulares para comparar con el match
    if (!((contraseña1.match(/(?:.*\d.*\d)/)) && (contraseña1.match(/[!@#$%^&*(),.?":{}|<>]/)) && (contraseña1.match(/[A-Z]/)) && (contraseña1.match(/[a-z]/))) ){
        alert("La contraseña debe tener: 2 números, 1 carácter especial, 1 letra mayúscula y 1 letra minúscula");
        correcto = false;
    }
    //Las contraseñas tienen que ser iguales
    let contraseña2 = document.forms[formulario]["Contraseña2"].value;
    if (contraseña2 !== contraseña1){
        alert("Las contraseñas no son iguales");
        correcto = false;
    }
    //La ciudad tiene que tener al menos tres caracteres
    let ciudad = document.forms[formulario]["Ciudad"].value;
    if (ciudad.length < 3){
        alert("La ciudad tiene que tener mas de 3 caracteres");
        correcto = false;
    }
    //El pais tiene que tener l menos tres caracteres
    let pais = document.forms[formulario]["Pais"].value;
    if (pais.length < 3){
        alert("El país tiene que tener mas de 3 caracteres");
        correcto = false;
    }

    let nombresHijos = [];
    let edadesHijos = [];
    let juguetesHijos = [];
    
    let numHijos = document.forms[formulario]["Hijos"].value;
    if (numHijos > 0){
        for (let i = 0; i < numHijos; i++) {
            let nombreHijo = document.forms[formulario][`hijoNombre${i}`].value;
            let edadHijo = document.forms[formulario][`hijoEdad${i}`].value;
            let jugueteHijo = document.forms[formulario][`hijoJuguete${i}`].value;

            nombresHijos.push(nombreHijo);
            edadesHijos.push(edadHijo);
            juguetesHijos.push(jugueteHijo);


            if (nombreHijo.length < 3) {
                alert(`El nombre del hijo/a ${i+1} debe tener al menos 3 caracteres.`);
                correcto = false;

            }
        }
    }
    if (correcto){
        //Si es correcto
        let correo = document.forms[formulario]["Correo"].value;
        let genero = document.forms[formulario]["Genero"].value;
        let tipo_usr = document.forms[formulario]["Tipo_usuario"].value;
        if(formulario == 'formulario1'){
            let persona ={
                name: user,
                contraseña: contraseña1,
                correo: correo,
                ciudad: ciudad,
                pais: pais,
                genero: genero,
                carrito : {
                    numero_objetos : 0
                },
                pedidos : {
                    numero_pedidos : 0
                },
                tipo: tipo_usr,
                numero_hijos: numHijos,
                numero_cartas: 0
            }
            for (let i = 0; i < nombresHijos.length; i++) {
                persona[`nombreHijo${i}`] = nombresHijos[i];
                persona[`edadHijo${i}`] = edadesHijos[i];
                persona[`jugueteHijo${i}`] = juguetesHijos[i];

            }
            localStorage.setItem(user, JSON.stringify(persona));
            mostrar_ocultar("pop_up_registro", "none");
            alert("Se ha registrado correctamente");
        }
        else if(formulario == 'formulario3'){
            let usuario_iniciado = localStorage.getItem("Usuario_iniciado");
            let data_storage = getUserData(usuario_iniciado);

            if (user != usuario_iniciado){
                data_storage.name = user;
                localStorage.removeItem(usuario_iniciado);
            }
            data_storage.contraseña = contraseña1;
            data_storage.correo = correo;
            data_storage.ciudad = ciudad;
            data_storage.pais = pais;
            data_storage.genero = genero;
            data_storage.numero_hijos = numHijos;

            for (let i = 0; i < nombresHijos.length; i++) {
                data_storage[`nombreHijo${i}`] = nombresHijos[i];
                data_storage[`edadHijo${i}`] = edadesHijos[i];
                data_storage[`jugueteHijo${i}`] = juguetesHijos[i];
            }
            localStorage.setItem(user, JSON.stringify(data_storage));
        }
    }
    //Si no son correctos 
    else{
        //Para que no se borren los datos si son incorrectos
        event.preventDefault();
    }
}


function getUserData(username) {
    //Recuperar los objetos del localStorage
    let userData = localStorage.getItem(username);
    if (userData) {
        return JSON.parse(userData);
    } else {
        return null;
    }
}

function inicioSesion() {
    event.preventDefault(); //No recargue la pagina al salir de la función
    let correcto = true;
    let user_inicio = document.forms["formulario2"]["Nombre_inicio"].value;
    let data_storage = getUserData(user_inicio);


    if(data_storage == null){
        alert("Este usuario no esta registrado");
        correcto = false;
    }
    else {
        let contraseña_storage = data_storage.contraseña;
        let contraseña_inicio = document.forms["formulario2"]["Contraseña1_inicio"].value;

        if(contraseña_storage !== contraseña_inicio){
            alert("Contraseña incorrecta");
            correcto = false;
        }
    }

    if (correcto){
        
        if( data_storage.tipo == "Adulto"){
            document.getElementById("perfil_adulto").style.display = "flex";
        }
        else{
            document.getElementById("perfil_niño").style.display = "flex";
        }        
        mostrar_ocultar("pop_up_inicio","none");

        let botones = document.getElementsByClassName("boton");
        for (let i = 0; i < botones.length; i++) {
            botones[i].style.display = "none";
        }
        localStorage.setItem("Usuario_iniciado", data_storage.name);   //Guardamos el usuario que esta iniciado sesion en este momento
    }
}


function cerrarSesion(){
    //Ocultamos menu y perfil
    mostrar_ocultar("pop_up_menu", "none");
    mostrar_ocultar("perfil_niño", "none");
    mostrar_ocultar("perfil_adulto", "none");


    let botones = document.getElementsByClassName("boton");
    for (let i = 0; i < botones.length; i++) {
        botones[i].style.display = "flex";
        }
    localStorage.setItem("Usuario_iniciado", "None");
}


function mostrarCamposHijos(formulario, id) {
    //Añadimos entradas al formulario segun cuantos hijos tenga
    let numHijos = document.forms[formulario]["Hijos"].value;
    let camposHijos = document.getElementById(id);
    camposHijos.innerHTML = "";

    for (let i = 0; i < numHijos; i++) {
        camposHijos.innerHTML += `
            <div>
            <label for="hijoNombre${i}">Nombre del hijo/a ${i+1}:<br> </label>
            <input type="text" name="hijoNombre${i}" id="hijoNombre${i}" class = "cajas_cuestionario"><br><br>

            <label for="hijoEdad${i}">Edad del hijo/a ${i+1}:<br> </label>
            <input type="number" name="hijoEdad${i}" id="hijoEdad${i}" min="0" class = "cajas_cuestionario"><br><br>

            <label for="hijoJuguete${i}">Juguetes favoritos de hijo ${i+1}:<br> </label>
            <input type="text" name="hijoJuguete${i}" id="hijoJuguete${i}" min="0" class = "cajas_cuestionario"><br><br>
            </div>
        `;
    }
}

function enviarCarta(){
    let correcto = true;

    let usuario_iniciado =  localStorage.getItem("Usuario_iniciado");

    if (usuario_iniciado != "None"){
        let data_storage = getUserData(usuario_iniciado);
        if( data_storage.tipo == "Adulto"){
            var perfil = document.getElementById("perfil_adulto");
        }
        else{
            var perfil = document.getElementById("perfil_niño");
        }
    }

    if ( window.getComputedStyle(perfil).display  == "none"){ //Comprobacion de inicio de sesion
        alert("Primero inicia sesion");
        correcto = false;
    }
    else{
        let correo = document.getElementById("Correo_carta").value;

        let usuario_iniciado = localStorage.getItem("Usuario_iniciado");

        let data_storage = getUserData(usuario_iniciado);

        let correo_guardado = data_storage.correo;
        if (correo !== correo_guardado){ //Comprobacion de mismo correo
            alert("Debes usar el correo vinculado a tu cuenta");
            correcto = false;
        }

        if (correcto){
            let nombre_carta = document.getElementById("Nombre_carta").value;
            let ciudad = document.getElementById("Ciudad_carta").value;
            let pais = document.getElementById("Pais_carta").value;
            let texto = document.getElementById("Carta_carta").value;

            let carta = {
                nombre_carta: nombre_carta,
                correo: correo,
                ciudad: ciudad,
                pais: pais,
                texto: texto
            }
            let numero = data_storage.numero_cartas
            data_storage[`carta${numero}`] = carta;
            data_storage.numero_cartas++;
            localStorage.setItem(data_storage.name, JSON.stringify(data_storage));
            alert("Carta enviada correctamente");
        }
    }
}


function actualizarContador() {
    // Fecha objetivo: 24 de diciembre a las 23:59
    let fechaObjetivo = new Date('December 24, 2024 23:59:00').getTime();
    let ahora = new Date().getTime();
    let diferencia = fechaObjetivo - ahora;

    // Calcular dias, horas, minutos y segundos
    let dias = Math.floor(diferencia / (1000 * 60 * 60 * 24));
    let horas = Math.floor((diferencia % (1000 * 60 * 60 * 24)) / (1000 * 60 * 60));
    let minutos = Math.floor((diferencia % (1000 * 60 * 60)) / (1000 * 60));
    let segundos = Math.floor((diferencia % (1000 * 60)) / 1000);

    document.getElementById('contador').innerHTML =
        dias + " días, " + horas + " horas, " + minutos + " minutos, " + segundos + " segundos";

    if (diferencia <= 0) {
        clearInterval(intervalo);
        document.getElementById('contador').innerHTML = "Ya es Navidad";
    }
}



function borrar_carta(i){
    //Usamos el usuario iniciado para saber en que objeto del localStorage estamos
    let usuario_iniciado = localStorage.getItem("Usuario_iniciado");
    let data_storage = getUserData(usuario_iniciado);
    

    for (let j = i; j< data_storage.numero_cartas-1; j++){
        data_storage[`carta${j}`] = data_storage[`carta${j+1}`];
    }
   
    delete data_storage[`carta${data_storage.numero_cartas - 1}`];
    data_storage.numero_cartas--;

    localStorage.setItem(usuario_iniciado, JSON.stringify(data_storage));
    colocar_cartas();
    
}

function colocar_cartas() {
    let usuario_iniciado = localStorage.getItem("Usuario_iniciado");
    let data_storage = getUserData(usuario_iniciado);

    if (data_storage.numero_cartas > 0){
        mostrar_ocultar("pop_up_cartas", "flex");
        
        let container = document.getElementById("container_drag");
        container.innerHTML = "";
        
        for (let i = 0; i < data_storage.numero_cartas; i++) {
            let carta = data_storage[`carta${i}`];


            container.innerHTML += `
            <div class="carta_pop" id="carta_${i}" draggable="true" ondragstart="drag(event)">
                    <div>
                        <h2>Carta${i}</h2>
                        <p><strong>${carta.nombre_carta}</strong></p>
                        <p>${carta.ciudad}<br>${carta.pais}</p>
                    </div>
                    <p>${carta.texto}</p>
                <button onclick="confirmar(borrar_carta, '${i}')">Borrar</button>
            </div>
            `;
        }
    }
    else{
        mostrar_ocultar('pop_up_cartas', 'none');
        alert("No tienes ninguna carta");
    }
}

function drag(event) {
    event.dataTransfer.setData("id", event.target.id);
}

function allowDrop(event) {
    event.preventDefault();
}

function drop(event) {
    event.preventDefault();
    const cartaId = event.dataTransfer.getData("id");
    const carta = document.getElementById(cartaId);
    const dropZone = event.target;

    if (dropZone.id === "container_drag") {
        dropZone.appendChild(carta);
    }
}


function cambiar_datos(){
    //Añadimos el formulario desde js para poder poner la informacion del usuario como predeterminada
    document.getElementById("pop_up_datos").style.display = "flex";


    let usuario_iniciado = localStorage.getItem("Usuario_iniciado");
    let data_storage = getUserData(usuario_iniciado);

    let datos = document.getElementById("pop_up_datos");
    
    datos.innerHTML += `
        <form id = "formulario3" class="formulario">
        
        <h3>Datos Personales</h3>
        
        <div>
        <label for="Nombre">Nombre de usuario: <br></label>
        <input type="text" name="Nombre" value="${data_storage.name}" class="cajas_cuestionario"><br>
        </div>

        <div>
        <label for="Contraseña1">Contraseña: <br></label>
        <input type="password" name="Contraseña1"  value="${data_storage.contraseña}" class="cajas_cuestionario"><br>
        </div>

        <div>
        <label for="Contraseña2">Repetir contraseña: <br></label>
        <input type="password" name="Contraseña2" value="${data_storage.contraseña}" class="cajas_cuestionario"><br>
        </div> 

        <div>
        <label for="Correo">Correo electrónico: <br></label>
        <input type="email" name="Correo" value="${data_storage.correo}"class="cajas_cuestionario"><br>
        </div>

        <div>
        <label for="Ciudad">Ciudad: <br></label>
        <input type="text" name="Ciudad"  value="${data_storage.ciudad}" class="cajas_cuestionario"><br>
        </div>

        <div>
        <label for="Pais">Pais: <br></label>
        <input type="text" name="Pais" value="${data_storage.pais}" class="cajas_cuestionario"><br>
        </div>

        <div>
        <label>Género: <br></label>
        <select id = "Genero" value="${data_storage.genero}">
            <option value="Masculino">Masculino</option>
            <option value="Femenino">Femenino</option>
            <option value="Otro">Otro</option>
            <option value="No">Prefiero no decirlo</option>
        </select><br><br>
        </div>

        <div>
        <label for="Hijos">¿Cuántos hijos / hijas tienes?: <br></label>
        <input type="number" min="0" name="Hijos" id="Hijos" value="${data_storage.numero_hijos}" class="cajas_cuestionario" onchange="mostrarCamposHijos('formulario3', 'camposHijos2')" ><br><br>
        </div>
        
        <div id="camposHijos2"></div>

        <input class="submit" type="submit" value="Aceptar" onclick="recogerDatos('formulario3')">
        <input class="submit" type="reset" value="Resetear" onclick="confirmar()">
        <button onclick="confirmar_cancelar( mostrar_ocultar, 'pop_up_datos', 'none')" class="cancelar">Cancelar</button>

        </form>
    `;

    let camposHijos2 = document.getElementById("camposHijos2");
    for (let i = 0; i < data_storage.numero_hijos; i++) {
        camposHijos2.innerHTML += `
            <div>
            <label for="hijoNombre${i}">Nombre del hijo/a ${i+1}:<br> </label>
            <input type="text" name="hijoNombre${i}" id="hijoNombre${i}"  value="${data_storage[`nombreHijo${i}`]}" class = "cajas_cuestionario"><br><br>

            <label for="hijoEdad${i}">Edad del hijo/a ${i+1}:<br> </label>
            <input type="number" name="hijoEdad${i}" id="hijoEdad${i}" min="0" value="${data_storage[`edadHijo${i}`]}" class = "cajas_cuestionario"><br><br>

            <label for="hijoJuguete${i}">Juguetes favoritos de hijo ${i+1}:<br> </label>
            <input type="text" name="hijoJuguete${i}" id="hijoJuguete${i}" min="0" value="${data_storage[`jugueteHijo${i}`]}" class = "cajas_cuestionario"><br><br>
            </div>
        `;
    }

}

function mostrar_ocultar(id_elemento, display){ //funcion para cambiar los display de cualquier id
    document.getElementById(id_elemento).style.display = display;

}

function confirmar(parametro, arg1, arg2){ //Funcion para todos los mensajes de confirmación
    let eleccion = window.confirm("Estas seguro de que quieres realizar la accion");

    if (eleccion){
        //Si la funcion obtiene parametros realiza la funcion que este en ellos pero puede no recibir nada por parametro
        parametro(arg1 ,arg2);
    }
    else{
        //Cuando cancelas en el menu de confirmar no realiza ninguna accion
        event.preventDefault();
    }
}

function confirmar_cancelar(parametro, arg1, arg2){
    //Para que el cancelar del segundo formulario no te saque de la sesion
    let eleccion = window.confirm("Estas seguro de que quieres realizar la accion");
    
    event.preventDefault();
    if (eleccion){
        parametro(arg1 ,arg2);
    }
}


let perfilNino = document.getElementById('perfil_niño');
perfilNino.addEventListener('click', function() {
    mostrar_ocultar('pop_up_menu', 'flex');
});

let perfilAdulto = document.getElementById('perfil_adulto');
perfilAdulto.addEventListener('click', function() {
    mostrar_ocultar('pop_up_menu', 'flex');
});