const juego = document.getElementById("juego");
const barra = document.getElementById("barra");
const pelota = document.getElementById("pelota");
const marcador = document.getElementById("marcador");
const botonInicio = document.getElementById("boton_inicio");

let pelotaX = 0, pelotaY = 100;
let velocidadPelotaX = 2, velocidadPelotaY = 2;
let barraX = 0;
let puntuacion = 0;
let Intervalo_juego;

function EmpezarJuego() {
    puntuacion = 0;
    marcador.textContent = "Puntos: 0";
    pelotaX = 0;
    pelotaY = 0;
    barraX = 0;
    velocidadPelotaX = 6;
    velocidadPelotaY = 6;
    Intervalo_juego = setInterval(ActualizarJuego, 16);
}

function AcabarJuego() {
    clearInterval(Intervalo_juego);
    alert("Puntuacion final: " + puntuacion);
}

function ActualizarJuego() {
    pelotaX += velocidadPelotaX;
    pelotaY += velocidadPelotaY;

    // Colisiones de la pelota con las paredes
    if (pelotaX <= 0 || pelotaX >= juego.clientWidth - pelota.clientWidth) {
        velocidadPelotaX *= -1;
    }
    if (pelotaY <= 0) {
        velocidadPelotaY *= -1;
    }

    // Colisiones con la barra
    if (
        pelotaY + pelota.clientHeight >= barra.offsetTop &&
        pelotaX + pelota.clientWidth >= barraX &&
        pelotaX <= barraX + barra.clientWidth
    ) {
        velocidadPelotaY *= -1;
        puntuacion++;
        marcador.textContent = "Puntos: " + puntuacion;
    }

    // Pelota sale por la parte de abajo
    if (pelotaY > juego.clientHeight) {
        AcabarJuego();
    }

    pelota.style.left = pelotaX + "px";
    pelota.style.top = pelotaY + "px";
}

// Mover la barra 
document.addEventListener("keydown", (event) => {
    const velociddBarra = 40; // Velocidad de la barra

    if ((event.key === "a" || event.key === "A") && barraX > 0) {
        barraX -= velociddBarra;
        
    }
    if ((event.key === "d" || event.key === "D") && barraX < juego.clientWidth - barra.clientWidth) {
        barraX += velociddBarra;
       
    }
    barra.style.left = barraX + "px";
});

botonInicio.addEventListener("click", EmpezarJuego);



let botonCerrar = document.getElementById("boton_cerrar");

botonCerrar.addEventListener("click", () => {
    window.close();  // Esto intentará cerrar la ventana actual
});