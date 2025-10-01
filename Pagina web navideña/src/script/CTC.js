let puntuacion = 0;
let juego_tiempo = 90;
let marcador = document.getElementById("marcador");
let contador_juego = document.getElementById("contador_juego");

function reset_marcador(){
    puntuacion = 0;
    marcador.textContent = `Puntos: ${puntuacion}`;
}
let intervalo2 
var ejecutando = false
var detener = false



function cuentaRegresiva() {
    detener = false
    if(ejecutando) return;
    ejecutando = true
        intervalo2 = setInterval(() => {
            if (!detener) {
                if (juego_tiempo > 0) {
                    juego_tiempo--;
                    contador_juego.textContent = `Segundos Restantes: ${juego_tiempo}`;
                }
                else{
                    clearInterval(intervalo2)
                    mostrar_ocultar("circulo", "none");
                    ejecutando = false;
                    alert("Se acabo el tiempo");
                }
            }
            else {
                clearInterval(intervalo2)
            }
            
        }, 1000);
    
}


function reset_contador(){
    detener = true
    ejecutando = false
    juego_tiempo = 90;
    contador_juego.textContent = `Segundos Restantes: ${juego_tiempo}`;
    mostrar_ocultar("circulo","none");
}


$(document).ready(function(){
    $('#circulo').click(function(){
        let juego1 = document.getElementById("juego");
        let contenedor = juego1.getBoundingClientRect();
        let margen_width = Math.random() * (contenedor.width - 60);
        let margen_height = Math.random() * (contenedor.height - 60);

        puntuacion++;
        marcador.textContent = `Puntos: ${puntuacion}`;

        $(this).animate({
            left: margen_width,
            top: margen_height
        });
    });
});


function mostrar_ocultar(id_elemento, display){ //funcion para cambiar los display de cualquier id
    document.getElementById(id_elemento).style.display = display;

}



let botonCerrar = document.getElementById("boton_cerrar");
botonCerrar.addEventListener("click", () => {
    window.close();  // Esto intentará cerrar la ventana actual
});