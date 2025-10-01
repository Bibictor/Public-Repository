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

/*Iniciar sesion si lo estaba en la página principal*/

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



function getUserData(username) {
  //Recuperar los objetos del localStorage
  let userData = localStorage.getItem(username);
  if (userData) {
      return JSON.parse(userData);
  } else {
      return null;
  }
}


let CTC = document.getElementById('CTC');
CTC.addEventListener('click', function() {
  window.open('CTC.html');
});

let pong = document.getElementById('pong');
pong.addEventListener('click', function() {
  window.open('pong.html');
});

/*Pizarra interactiva */

let canvas = document.getElementById('pizarra');
let ctx = canvas.getContext('2d');

// Función para redimensionar el canvas
function ajustarCanvas() {
  const container = document.querySelector('.pizarra-container');
  canvas.width = container.offsetWidth * 0.75;
  canvas.height = container.offsetWidth * 0.3;
  ctx.lineWidth = 5;
  ctx.lineCap = 'round';
  ctx.strokeStyle = 'lightgray';
}
// Configuración inicial
ajustarCanvas();

// Configuración del contexto del canvas
ctx.lineWidth = 5;
ctx.lineCap = 'round';
ctx.strokeStyle = 'lightgray';

let dibujando = false;

function empezarDibujo(evento) {
  dibujando = true;
  ctx.beginPath();
  ctx.moveTo(evento.offsetX, evento.offsetY);
}

function dibujar(evento) {
  if (!dibujando) return;
  ctx.lineTo(evento.offsetX, evento.offsetY);
  ctx.stroke();
}

function terminarDibujo() {
  dibujando = false;
  ctx.closePath();
}

// Eventos de dibujo
canvas.addEventListener('mousedown', empezarDibujo);
canvas.addEventListener('mousemove', dibujar);
canvas.addEventListener('mouseup', terminarDibujo);
canvas.addEventListener('mouseout', terminarDibujo);

// Evento para redimensionar el canvas al cambiar el tamaño de la ventana
window.addEventListener('resize', ajustarCanvas);




//Karaoke

// Lista de videos con títulos y rutas
/* const videos va a ser para almacenar los videos que se van a reproducir*/
const videos = [
  {title: 'All I Want For Christmas Is You', path: 'videos/all_i_want_for_christmas_is_you.mp4'},
  {title: 'Baby Please Come Home', path: 'videos/baby_please_come_home.mp4'},
  {title: 'Have Yourself A Merry Little Christmas', path: 'videos/have_yourself_a_merry_little_christmas.mp4'},
  {title: 'Holly Jolly Christmas', path: 'videos/holly_jolly_christmas.mp4'},
  {title: 'It\'s Beginning To Look A Lot Like Christmas', path: 'videos/its_beginning_to_look_a_lot_like_christmas.mp4'},
  {title: 'Jingle Bell Rock', path: 'videos/jingle_bell_rock.mp4'},
  {title: 'Let It Snow', path: 'videos/let_it_snow.mp4'},
  {title: 'Santa Claus Is Coming To Town', path: 'videos/santa_claus_is_coming_to_town.mp4'},
  {title: 'White Christmas', path: 'videos/white_christmas.mp4'},
  {title: 'Winter Wonderland', path: 'videos/winter_wonderland.mp4'},
  {title: 'Last Christmas - Wham!', path: 'videos/last_christmas.mp4'},
  {title: 'Mis Deseos / Feliz Navidad', path: 'videos/mis_deseos_feliz_navidad.mp4'}
];

// funcion para crear la cuadricula de videos
function crearCuadriculaVideos(videosFiltrados) {
  const videoGrid = document.getElementById('video-grid'); /* video-grid es el id de la cuadricula */
  const noResultMessage = document.getElementById('no-result-message'); /* no-result-message es el id del mensaje */

  videoGrid.innerHTML = ''; /* limpiar la cuadricula */

  if (videosFiltrados.length === 0) { /* si no hay videos filtrados */
      noResultMessage.style.display = 'block'; /* entonces mostrar el mensaje */
      return;
  }

  noResultMessage.style.display = 'none'; /* si hay videos filtrados, ocultar el mensaje */

  /* agregar los videos filtrados a la cuadricula */
  videosFiltrados.forEach(video => {
      const videoItem = `
          <div class="video-item"> 
              <h4 class="video-title">${video.title}</h4>
              <video class="video-player" controls>
                  <source src="${video.path}" type="video/mp4">
                  Tu navegador no soporta la reproducción de videos.
              </video>
          </div>`;
      videoGrid.innerHTML += videoItem;
  });
}

// Inicializa con todos los videos
crearCuadriculaVideos(videos);

// Buscar videos
function buscarCancion() { /* funcion para buscar videos */
  const input = document.getElementById('buscador').value.toLowerCase(); /* buscador es el id de la barra de busqueda */
  const videosFiltrados = videos.filter(video => video.title.toLowerCase().includes(input)); /* filtrar los videos que contienen el texto de la barra de busqueda */
  crearCuadriculaVideos(videosFiltrados); /* crear la cuadricula de videos con los videos filtrados */
}
