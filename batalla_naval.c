#include "oponente.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

const int TABLERO_TAM = 10;
const int TABLERO_FILAS = TABLERO_TAM;
const int TABLERO_COLUMNAS = TABLERO_TAM;

const int LARGO_BARCO_5 = 5;
const int LARGO_BARCO_4 = 4;
const int LARGO_BARCO_3 = 3;
const int LARGO_BARCO_2 = 2;

const int CANTIDAD_BARCOS_LARGO_5 = 1;
const int CANTIDAD_BARCOS_LARGO_4 = 1;
const int CANTIDAD_BARCOS_LARGO_3 = 2;
const int CANTIDAD_BARCOS_LARGO_2 = 1;

const int CANT_BARCOS = CANT_LARGO_5 + CANT_LARGO_4 + CANT_LARGO_3 + CANT_LARGO_2;

const char DIR_NORTE = 'N';
const char DIR_SUR = 'S';
const char DIR_ESTE = 'E';
const char DIR_OESTE = 'O';

const char RES_AGUA = 'A';
const char RES_TOCADO = 'T';
const char RES_HUNDIDO = 'H';

const char MARCA_AGUA = 'A';
const char MARCA_TOCADO = 'T';
const char MARCA_HUNDIDO = 'H';
const char MARCA_DESCONOCIDO = '.';
const char MARCA_BARCO = 'B';

#define SEPARADOR_CSV ";"
#define SEPARADOR_COORDENADAS ";"
const char *PATRON_BARCO_EN_ARCHIVO = " %d " SEPARADOR_CSV " %d " SEPARADOR_CSV " %c " SEPARADOR_CSV " %d \n";
const char *PATRON_COORDENADA_ENTRADA = " %d " SEPARADOR_COORDENADAS " %d \n";
const int MAX_LINEA = 128;
const int MAX_NOMBRE_ARCHIVO = 256;

const int INDICE_USUARIO_BASE = 1;

const char MENSAJE_USO[] = "Uso: ./batalla_naval <archivo_barcos> <archivo_reporte>\n";
const int INDICE_DE_ARG_ARCHIVO_BARCOS = 1;
const int INDICE_DE_ARG_ARCHIVO_REPORTE = 2;
const int CANT_ARGUMENTOS = 3;
const int NO_ERR = 0;
const int ERR_ARGS = -1;
const int ERR_ARCHIVO = -2;
const int ERR_FORMATO = -3;
const int ERR_VALIDACION = -4;

const int COORD_MIN_INTERNAL = 0;
const int COORD_MAX_INTERNAL = (TABLERO_TAM - 1);

typedef struct jugador {

} jugador_t;

int cargar_archivo_barcos(const char *ruta_archivo_barcos, barco_t *barcos_jugador) {
  FILE *archivo_barcos = fopen(ruta_archivo_barcos, "r");
  if (archivo_barcos == NULL) {
    return ERR_ARCHIVO;
  }
  barco_t barco_leido;
  int elementos_obtenidos = fscanf(archivo_barcos, PATRON_BARCO_EN_ARCHIVO, &barco_leido.posiciones->fila, &barco_leido.posiciones->columna, );
}

/*
 * Pre condiciones: Recibe las posiciones de los barcos del jugador (que fueron
 * leidos anteriormente del archivo), todas las posiciones de barcos_jugador
 * deben ser validas.
 * Post condiciones: Crea al jugador inicializando todos los campos del mismo.
 */
jugador_t *jugador_crear(barco_t barcos_jugador[CANT_BARCOS]) {
}

/*
 * Pre condiciones: Jugador debe estar previamente creado con `jugador_crear`.
 * La coordenada recibida debe ser válida.
 * Post condiciones: Devuelve:
 * --> A si la coordenada elegida es "Agua"
 * --> T si la coordenada elegida es un barco pero no todas sus posiciones
 *     fueron tocadas.
 * --> H si la coordenada elegida es un barco y todas sus posiciones fueron
 *     tocadas.
 */
char jugador_recibe_disparo(jugador_t *jugador, coordenada_t disparo) {
}

/*
 * Pre condiciones: Jugador debe estar previamente creado con `jugador_crear`.
 * Post condiciones: Devuelve la coordenada del disparo del jugador.
 */
coordenada_t jugador_realiza_disparo(jugador_t *jugador) {
}

/*
 * Pre condiciones: Jugador debe estar previamente creado con `jugador_crear`.
 * Post condiciones: Elimina al jugador de la memoria junto con todos sus
 * campos.
 */
void jugador_destruir(jugador_t *jugador) {
}

int main(int argc, char *argv[]) {
  if (argc != CANT_ARGUMENTOS) {
    printf("%s", MENSAJE_USO);
    return ERR_ARGS;
  }

  const char *RUTA_ARCHIVO_BARCOS = argv[INDICE_DE_ARG_ARCHIVO_BARCOS];
  const char *RUTA_ARCHIVO_REPORTE = argv[INDICE_DE_ARG_ARCHIVO_REPORTE];

  barco_t barcos_jugador[CANT_BARCOS];

  int retorno_carga_de_barcos = cargar_archivo_barcos(RUTA_ARCHIVO_BARCOS, barcos_jugador);

  // jugador_t jugador = jugador_crear(RUTA_ARCHIVO_BARCOS, barcos_jugador);

  return 0;
}
