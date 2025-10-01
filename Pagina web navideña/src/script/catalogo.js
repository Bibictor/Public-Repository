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
      document.getElementById("botonCarrito").style.display = "none";
      document.getElementById("Experiencias").style.display = "none";
      document.getElementById("nav_experiencias").style.display = "none";

      let precios = document.querySelectorAll(".precio")
      
      precios.forEach(precio => {
        precio.style.display = 'none';
      });
      
  }

  let botones = document.getElementsByClassName("boton");
  for (let i = 0; i < botones.length; i++) {
      botones[i].style.display = "none";
  }
  localStorage.setItem("Usuario_iniciado", data_storage.name);   //Guardamos el usuario que esta iniciado sesion en este momento
}


/*Inicio sesion y login en pagina principal*/

function redirigir(){
  alert("Para realizar cualquier accion de usuario vaya a la pagina principal (Home)")
}


let perfilAdulto = document.getElementById("perfil_adulto");
perfilAdulto.addEventListener('click', function() {
  redirigir()
});


let perfilNino = document.getElementById('perfil_niño');
perfilNino.addEventListener('click', function() {
  redirigir()
});


function getUserData(username) {
  //Recuperar los objetos del localStorage
  let userData = localStorage.getItem(username);
  if (userData) {
      return JSON.parse(userData);
  } else {
      return null;
  }
}


// Filtrar los productos por categoría
function filtroProductos(event) {
  event.preventDefault();
  const categoria = document.getElementById('categoria').value;
  const products = document.querySelectorAll('.producto');

  products.forEach(product => {
      if (categoria === 'all' || product.dataset.categoria === categoria) {
          product.style.display = 'block';
      } else {
          product.style.display = 'none';
      }
  });
}
// Mostrar detalles del producto
function verDetalles(nombre, precio, imagen, descripcion) {
  let usuario_iniciado =  localStorage.getItem("Usuario_iniciado");
  let data_storage = getUserData(usuario_iniciado);
  const popupJuguete = document.createElement('div');
  popupJuguete.classList.add('popupJuguete');
  const cajaContenido = document.createElement('div');
  cajaContenido.classList.add('cajaContenidoJuguete');

  const botonCerrar = document.createElement('div');
  botonCerrar.classList.add('botonCerrar');
  botonCerrar.innerHTML = '&times;';
  botonCerrar.onclick = () => closePopup(popupJuguete);

  const imagenJuguete = document.createElement('img');
  imagenJuguete.src = imagen;
  imagenJuguete.alt = nombre;
  imagenJuguete.classList.add('popupImagen');

  const cajaTexto = document.createElement('div');
  cajaTexto.classList.add('cajaTexto');
  const nombreJuguete = document.createElement('h2');
  nombreJuguete.textContent = nombre;

  
  const precioJuguete = document.createElement('p');
  precioJuguete.textContent = `Precio: ${precio}`;
  
  const descripcionJuguete = document.createElement('p');
  descripcionJuguete.textContent = `${descripcion}`;
  const añadirCarrito = document.createElement('button');
  añadirCarrito.textContent = 'Añadir al carrito';
  añadirCarrito.classList.add('botonAñadirCarrito');
  añadirCarrito.onclick = () => añadiralCarrito(nombre, precio, imagen);
  

  cajaTexto.appendChild(nombreJuguete);
  if (data_storage.tipo == "Adulto"){
    cajaTexto.appendChild(precioJuguete);
  }
  cajaTexto.appendChild(descripcionJuguete);
  if (data_storage.tipo == "Adulto"){
    cajaTexto.appendChild(añadirCarrito);
  }

  //Juntarlo todo en la caja
  cajaContenido.appendChild(botonCerrar);
  cajaContenido.appendChild(imagenJuguete);
  cajaContenido.appendChild(cajaTexto);


  //Metemos la caja en un div
  popupJuguete.appendChild(cajaContenido);

  // Añadir la capa de popupJuguete al body
  document.body.appendChild(popupJuguete);
}

function closePopup(popupJuguete) {
   popupJuguete.remove();
}

function añadiralCarrito(nombre, precio, imagen) {

  let usuario_iniciado = localStorage.getItem("Usuario_iniciado");
  let data_storage = getUserData(usuario_iniciado);
    producto_encontrado = false;
    if (data_storage.carrito.numero_objetos != 0){
      for (let i = 0; i < data_storage.carrito.numero_objetos; i++) {
        if (data_storage.carrito[`producto${i}`].nombre == nombre){
          data_storage.carrito[`producto${i}`].cantidad ++;
          producto_encontrado = true;
          break; 
        }
        
      }
    }
    if (producto_encontrado == false ){
      const producto = { nombre, precio, imagen, cantidad: 1 };
      data_storage.carrito[`producto${data_storage.carrito.numero_objetos}`] = producto;
      data_storage.carrito.numero_objetos ++
    }
    
    
    localStorage.setItem(usuario_iniciado, JSON.stringify(data_storage));
   
    alert(`${nombre} se ha añadido al carrito.`);

    const popupJuguete = document.querySelector('.popupJuguete');
    closePopup(popupJuguete);
  
}

function abrirCarrito() {
  let usuario_iniciado = localStorage.getItem("Usuario_iniciado");
  let data_storage = getUserData(usuario_iniciado);
  if (data_storage.carrito.numero_objetos > 0){
    let precio_total = 0;
    document.getElementById("popupCarrito").style.display = "block";
    let carrito = document.getElementById("popupCarrito");
    carrito.innerHTML = "<div class='botonCerrar' onclick='cerrarCarrito()' >&times</div><h2>Mi Carrito</h2>";
    for (let i = 0; i < data_storage.carrito.numero_objetos; i++) {
      precio_total += parseFloat(data_storage.carrito[`producto${i}`].precio) * parseInt(data_storage.carrito[`producto${i}`].cantidad)
      let producto = data_storage.carrito[`producto${i}`];
      
      carrito.innerHTML += `
      <div class="cajaContenidoCarrito">
          <img src="${producto.imagen}" class="popupImagen">
          <div class="cajaTexto">
              <h3>${producto.nombre}</h3>
              <p>Precio(ud.): ${producto.precio}€</p>
              <p>Cantidad: ${producto.cantidad}</p>
              <div class="cajaContenidoCarrito">
              <button class="botonSumaResta" onclick="cambiarCantidad('suma', '${i}')">+</button>
              <button class="botonSumaResta" onclick="cambiarCantidad('resta', '${i}')">-</button>
              </div>
          </div>
      </div>
      `;
    }
    
    carrito.innerHTML += `<h2>Precio total : ${precio_total}€</h2><button class="botonRealizarPedido" onclick="realizarPedido()">Realizar pedido</button>`
  }
  else{
    cerrarCarrito();
    alert("No hay nada en tu carrito");
  }

}

function cerrarCarrito(){
  document.getElementById("popupCarrito").style.display = "none"
}

function cambiarCantidad(operacion, i) {
  let usuario_iniciado = localStorage.getItem("Usuario_iniciado");
  let data_storage = getUserData(usuario_iniciado);

  if (operacion === "suma") {
    data_storage.carrito[`producto${i}`].cantidad++;
  } else if (operacion === "resta") {
    data_storage.carrito[`producto${i}`].cantidad--;
    
    if (data_storage.carrito[`producto${i}`].cantidad === 0) {
      for (let j = parseInt(i); j < data_storage.carrito.numero_objetos - 1; j++) {
        data_storage.carrito[`producto${j}`] = data_storage.carrito[`producto${j + 1}`];
      }

      delete data_storage.carrito[`producto${data_storage.carrito.numero_objetos - 1}`];

      data_storage.carrito.numero_objetos--;
    }
  }

  // Actualizar el carrito en localStorage
  localStorage.setItem(usuario_iniciado, JSON.stringify(data_storage));

  // Refrescar el carrito en el popup
  abrirCarrito();
}


function realizarPedido(){
  let usuario_iniciado = localStorage.getItem("Usuario_iniciado");
  let data_storage = getUserData(usuario_iniciado);
  data_storage.pedidos[`pedido${data_storage.pedidos.numero_pedidos}`] = data_storage.carrito
  data_storage.pedidos.numero_pedidos ++;
  data_storage.carrito = { numero_objetos:0};
  alert("Tu pedido ha sido realizado correctamente");
  cerrarCarrito()
  localStorage.setItem(usuario_iniciado, JSON.stringify(data_storage));

}






// Seleccionamos todos los elementos con la clase 'producto'
const productos = document.querySelectorAll('.producto');

// Datos de cada producto en un array 
const productosData = [
    
  //Construcción
    { nombre: 'LEGO de Dobby', precio: '120.00', imagen: 'images/lego_bobby.png', descripcion: 'Construye tu propio Dobby, el elfo doméstico favorito de Harry Potter, con detalles adorables y mágicos.' },
    { nombre: 'LEGO flores silvestres', precio: '69.00', imagen: 'images/lego_flores.png', descripcion: 'Un colorido ramo de flores silvestres que nunca se marchita, perfecto para decorar cualquier espacio.' },
    { nombre: 'LEGO flores ciruelo', precio: '69.00', imagen: 'images/lego_flores2.png', descripcion: 'Una elegante representación de un ciruelo en flor, ideal para los amantes de la naturaleza y el diseño.' },
    { nombre: 'LEGO arbol de navidad', precio: '111.00', imagen: 'images/lego_arbol.png', descripcion: 'Celebra la temporada con este detallado árbol de Navidad, perfecto para decorar las fiestas.' },
    { nombre: 'LEGO R2-D2', precio: '172.00', imagen: 'images/lego_R2-D2.png', descripcion: 'Recrea el icónico droide de Star Wars con detalles auténticos y movimientos mecánicos impresionantes.' },
    { nombre: 'LEGO GROOT', precio: '73.00', imagen: 'images/lego_GROOT.png', descripcion: 'Construye a Groot, el entrañable personaje de Marvel, con expresión divertida y detalles únicos.' },
    { nombre: 'LEGO Avatar', precio: '156.00', imagen: 'images/lego_avatar.png', descripcion: 'Vive la magia de Pandora con este set inspirado en Avatar, lleno de detalles y colores vibrantes.' },
    { nombre: 'LEGO castillo', precio: '45.00', imagen: 'images/lego_castillo.png', descripcion: 'Un encantador castillo de Disney que transporta a los niños al mundo mágico de los cuentos de hadas.' },
    { nombre: 'LEGO porche', precio: '181.00', imagen: 'images/lego_porche.png', descripcion: 'Un set ideal para los fanáticos de los autos, con detalles fieles al icónico diseño del Porsche.' },
    { nombre: 'LEGO minifiguras', precio: '7.99', imagen: 'images/lego_minifiguras.png', descripcion: 'Una colección sorpresa de personajes LEGO para coleccionar e inspirar la imaginación.' },
    { nombre: 'LEGO Harry Potter', precio: '93.00', imagen: 'images/lego_harry.png', descripcion: 'Revive las escenas mágicas de Harry Potter con este set detallado del mundo de los magos.' },
    { nombre: 'LEGO Super Mario', precio: '59.00', imagen: 'images/lego_mario.png', descripcion: 'Lleva la diversión del mundo de Mario a la vida real con este interactivo set de LEGO.' },
    
    // Muñecas y figuras
    { nombre: 'Playmobil Reyes magos', precio: '20.00', imagen: 'images/playmobil_reyes.png', descripcion: 'Revive la magia de la Navidad con este set de los Reyes Magos, perfecto para recrear la tradición.' },
    { nombre: 'Playmobil avion', precio: '39.00', imagen: 'images/playmobil_avion.png', descripcion: 'Surca los cielos con este avión de Playmobil, listo para despegar hacia aventuras emocionantes.' },
    { nombre: 'Playmobil bomberos', precio: '27.00', imagen: 'images/playmobil_bomberos.png', descripcion: 'Ayuda a los héroes a apagar incendios con este completo set de bomberos y camión incluido.' },
    { nombre: 'Playmobil caravana', precio: '30.00', imagen: 'images/playmobil_caravana.png', descripcion: 'Vive las mejores vacaciones con esta caravana llena de detalles y diversión para la familia.' },
    { nombre: 'Playmobil autobus escolar', precio: '29.99', imagen: 'images/playmobil_escolar.png', descripcion: 'Lleva a los niños al colegio con este colorido y funcional autobús escolar.' },
    { nombre: 'Playmobil policia', precio: '45.99', imagen: 'images/playmobil_policia.png', descripcion: 'Protege la ciudad con este set de policías, equipado con estación y vehículos.' },
    { nombre: 'Barbie con perro', precio: '25.00', imagen: 'images/barbie_perro.png', descripcion: 'Barbie disfruta con su adorable cachorro y todos los accesorios necesarios para cuidarlo.' },
    { nombre: 'Barbie bailarina', precio: '34.00', imagen: 'images/barbie_bailarina.png', descripcion: 'Barbie se transforma en una hermosa bailarina con alas coloridas para un espectáculo mágico.' },
    { nombre: 'Barbie de boda', precio: '27.00', imagen: 'images/barbie_boda.png', descripcion: 'Celebra el día más especial con Barbie vestida de novia, acompañada de su familia y accesorios.' },
    { nombre: 'Barbie Dolls', precio: '40.00', imagen: 'images/barbie_dolls.png', descripcion: 'Un set lleno de diversión con diferentes Barbies listas para cualquier aventura o historia.' },
    { nombre: 'Muñeco rubio', precio: '25.00', imagen: 'images/barbie_ken.png', descripcion: 'Complementa tus historias con este muñeco rubio, el compañero perfecto para Barbie.' },
    { nombre: 'Barbie sirena', precio: '22.00', imagen: 'images/barbie_sirena.png', descripcion: 'Sumérgete en un mundo submarino con Barbie sirena, con una cola brillante y colores vibrantes.' },
    
    //Juguetes de Peluche
    { nombre: 'Peluche de aguacate', precio: '18.00', imagen: 'images/peluche_aguacate.png', descripcion: 'Un tierno aguacate con una carita sonriente, perfecto para los amantes de las frutas y la suavidad.' },
    { nombre: 'Peluche de Angel', precio: '15.99', imagen: 'images/peluche_angel.png', descripcion: 'Este dulce peluche rosado de orejas grandes es ideal para los pequeños que adoran personajes adorables.' },
    { nombre: 'Peluche de conejo', precio: '14.00', imagen: 'images/peluche_conejo.png', descripcion: 'Un encantador conejito beige, suave y perfecto para acompañar a los niños en sus aventuras.' },
    { nombre: 'Peluche de Elmo', precio: '27.00', imagen: 'images/peluche_elmo.png', descripcion: 'El icónico Elmo de Sesame Street, listo para dar abrazos y contagiar su alegría.' },
    { nombre: 'Peluche de fresa', precio: '12.00', imagen: 'images/peluche_fresa.png', descripcion: 'Una fresa tierna y sonriente, ideal para añadir un toque dulce a la colección de peluches.' },
    { nombre: 'Peluche interactivo furby', precio: '32.00', imagen: 'images/peluche_furby.png', descripcion: 'Divertido y colorido, este Furby interactivo entretendrá a los niños con su personalidad única.' },
    { nombre: 'Peluche de mono', precio: '22.00', imagen: 'images/peluche_monobebe.png', descripcion: 'Un simpático monito marrón con un biberón, listo para ser el mejor amigo de los más pequeños.' },
    { nombre: 'Peluche de perro', precio: '16.95', imagen: 'images/peluche_perro.png', descripcion: 'Un adorable cachorro con un huesito, ideal para quienes aman a los perritos.' },
    { nombre: 'Peluche de pinguino', precio: '25.00', imagen: 'images/peluche_pinguino.png', descripcion: 'Un pingüino azul con detalles encantadores, perfecto para los amantes de animales polares.' },
    { nombre: 'Peluche de pollito', precio: '17.00', imagen: 'images/peluche_pollito.png', descripcion: 'Este pequeño pollito amarillo es tan suave como entrañable, ideal para acurrucarse.' },
    { nombre: 'Peluche de spiderman', precio: '39.99', imagen: 'images/peluche_spiderman.png', descripcion: 'El héroe favorito en forma de peluche, perfecto para los fans de Marvel.' },
    { nombre: 'Peluche de stitch', precio: '19.00', imagen: 'images/peluche_stitch.png', descripcion: 'El travieso Stitch de Disney, siempre listo para nuevas aventuras con los niños.' },
    
    // Juguetes electrónicos
    { nombre: 'Mesa de mezclas', precio: '69.99', imagen: 'images/ciencia_mesa.png', descripcion: 'Ideal para pequeños DJs, esta mesa incluye luces y efectos de sonido para crear mezclas increíbles.' },
    { nombre: 'Reloj inteligente Stitch', precio: '54.99', imagen: 'images/ciencia_reloj.png', descripcion: 'Un smartwatch para niños con temática de Stitch, repleto de funciones como juegos, cronómetro y reloj.' },
    { nombre: 'Taller de geología', precio: '24.99', imagen: 'images/ciencia_cristales.png', descripcion: 'Un kit educativo para explorar minerales y gemas, perfecto para pequeños científicos.' },
    { nombre: 'Globo digital', precio: '99.99', imagen: 'images/ciencia_globo.png', descripcion: 'Un globo interactivo con funciones electrónicas para aprender sobre geografía de manera divertida.' },
    { nombre: 'Batería electrónica', precio: '89.99', imagen: 'images/ciencia_bateria.png', descripcion: 'Un set de batería portátil con pads y ritmos para iniciar a los niños en la música.' },
    { nombre: 'Microscopio Smart', precio: '39.99', imagen: 'images/ciencia_microscopio.png', descripcion: 'Herramienta científica para explorar el mundo microscópico, incluye accesorios educativos.' },
    { nombre: 'Karaoke', precio: '39.99', imagen: 'images/ciencia_karaoke.png', descripcion: 'Máquina de karaoke con micrófonos y luces, perfecta para fiestas y diversión en grupo.' },
    { nombre: 'Laboratorio 110 experimentos', precio: '24.99', imagen: 'images/ciencia_laboratorio.png', descripcion: 'Un completo kit de experimentos que fomenta el aprendizaje en ciencia y química.' },
    { nombre: 'Pincel mágico', precio: '32.00', imagen: 'images/ciencia_pincel.png', descripcion: 'Juego de pintura que combina creatividad y tecnología para pintar de forma especial y divertida.' },
    { nombre: 'Invernadero tecnológico', precio: '34.99', imagen: 'images/ciencia_invernadero.png', descripcion: 'Un mini-invernadero para aprender sobre el cultivo de plantas y el cuidado del medio ambiente.' },
    { nombre: 'Proyector espacial', precio: '42.00', imagen: 'images/ciencia_proyector.png', descripcion: 'Aparato que proyecta estrellas y constelaciones, ideal para explorar el espacio desde casa.' },
    { nombre: 'Telescopio multimedia', precio: '119.99', imagen: 'images/ciencia_telescopio.png', descripcion: 'Telescopio educativo que combina observación astronómica y tecnología para aprender del cosmos.' },

    // Juegos de mesa
    { nombre: 'Ahorcado', precio: '29.99', imagen: 'images/mesa_ahorcado.png', descripcion: 'Versión interactiva del clásico juego del ahorcado, donde puedes desafiar tus habilidades con palabras.' },
    { nombre: 'Cámara espía', precio: '39.99', imagen: 'images/mesa_espia.png', descripcion: 'Un emocionante juego que incluye una cámara espía para misiones secretas y aventuras de espionaje.' },
    { nombre: 'Monos locos', precio: '21.00', imagen: 'images/mesa_monos.png', descripcion: 'Divertido juego de habilidad donde debes retirar los palitos sin dejar caer a los monos.' },
    { nombre: 'Piratix', precio: '39.99', imagen: 'images/mesa_pirata.png', descripcion: 'Juego de mesa con un barco pirata y desafíos que incluyen estrategias y sorpresas marinas.' },
    { nombre: 'Sacamuelas', precio: '23.95', imagen: 'images/mesa_sacamuelas.png', descripcion: 'Clásico juego donde debes extraer los dientes de un cocodrilo sin activar su mordida.' },
    { nombre: 'Virus', precio: '24.95', imagen: 'images/mesa_virus.png', descripcion: 'Un dinámico juego de cartas donde debes erradicar virus y proteger tus órganos para ganar.' },
   
    //Experiencias
    { nombre: 'Trineo en el Polo Norte', precio: '150.00', imagen: 'images/trineo.jpg', descripcion: 'Viaja hasta el Polo Norte para disfrutar de un maravilloso paseo en trineo ¡Conoce el lugar donde empezó todo!'},
    { nombre: 'Visita al pueblo de Papá Noel', precio: '250.00', imagen: 'images/pueblo.jpg', descripcion: 'Conoce el auténtico pueblo de Papá Noel. En esta experiencia aprenderás como los elfos y el grandullón organizan la noche más mágica del año'},
    { nombre: 'Conoce a Papá Noel', precio: '15.00', imagen: 'images/conoce_papa_noel.jpg', descripcion: 'Ten una pequeña charla con tu héroe favorito de las Navidades ¡Aprovecha para pedirle tu regalo!'},
    { nombre: 'Día con los renos de Papá Noel', precio: '30.00', imagen: 'images/renos_experiencia.jpg', descripcion: 'Pásate un día cuidando de los renos de Papá Noel. En esta experiencia podrás conocer de primera mano a Rudolph y a sus amigos.'},
];



// Agregamos un event listener a cada producto
productos.forEach((producto, index) => {
  producto.addEventListener('click', () => {
      const { nombre, precio, imagen, descripcion } = productosData[index];
      verDetalles(nombre, precio, imagen, descripcion);
  });
});





