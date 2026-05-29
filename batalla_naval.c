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

enum direccion_barco {
  NORTE = 'N',
  SUR = 'S',
  ESTE = 'E',
  OESTE = 'O'
};

enum estados {
  AGUA = 'A',
  TOCADO = 'T',
  HUNDIDO = 'H'
};

const char MARCA_AGUA = 'A';
const char MARCA_TOCADO = 'T';
const char MARCA_HUNDIDO = 'H';
const char MARCA_DESCONOCIDO = '.';
const char MARCA_BARCO = 'B';

#define SEPARADOR_CSV ";"
#define SEPARADOR_COORDENADAS ";"
const char *PATRON_BARCO_EN_ARCHIVO = " %d " SEPARADOR_CSV " %d " SEPARADOR_CSV " %c " SEPARADOR_CSV " %d \n";
const char *PATRON_COORDENADA_ENTRADA = " %d " SEPARADOR_COORDENADAS " %d \n";

const char *MENSAJE_DISPARO_ERR_FORMATO = "Error: el formato del disparo ingresado es incorrecto. El formato correcto es: <fila>;<columna>\n";
const char *MENSAJE_DISPARO_ERR_COORDENADAS = "Error: las coordenadas del disparo deben estar entre 0 y 9.\n";
const char *MENSAJE_DISPARO_ERR_REPETIDO = "Ya se realizó un disparo a esa coordenada. Por favor, elija otra.\n";
const char *MENSAJE_USO = "Uso: ./batalla_naval <archivo_barcos> <archivo_reporte>\n";
const int CANT_ARGUMENTOS = 3;
const int INDICE_DE_ARG_ARCHIVO_BARCOS = 1;
const int INDICE_DE_ARG_ARCHIVO_REPORTE = 2;

enum codigos_error {
  NO_ERR = 0,
  ERR_ARGS = -1,
  ERR_ARCHIVO = -2,
  ERR_FORMATO_DIR = -4,
  ERR_FORMATO_EOF = -5,
  ERR_FORMATO_ELEMENTOS = -6,
  ERR_VALIDACION = -7,
  ERR_MEMORIA = -8,
  ERR_COORDENADAS = -9
};

const int NO_ENCONTRADO = -1;

const int COORD_MIN_INTERNAL = 0;
const int COORD_MAX_INTERNAL = (TABLERO_TAM - 1);

typedef struct vector_dinamico_coordenada {
  coordenada_t *elementos;
  int cantidad_elementos;
} vector_dinamico_coordenada_t;

typedef struct jugador {
  barco_t barcos[CANT_BARCOS];
  int barcos_enemigos_restantes;
  int barcos_restantes;
  vector_dinamico_coordenada_t disparos_realizados;
  vector_dinamico_coordenada_t disparos_recibidos;
} jugador_t;

typedef struct juego {
  jugador_t *jugador;
  oponente_t *oponente;
} juego_t;

/*
 * pre condiciones: -
 * post condiciones: Imprime el mensaje adicional y un mensaje específico según el código de error,
 * y devuelve el código de error recibido.
 */
int tirar_error(int codigo_error, const char *mensaje_adicional) {
  printf("\n%s\n", mensaje_adicional);

  switch (codigo_error) {
  case ERR_ARGS:
    printf("%s", MENSAJE_USO);
    break;
  case ERR_ARCHIVO:
    printf("Error al abrir el archivo.\n");
    break;
  case ERR_FORMATO_DIR:
    printf("Error en el formato de dirección del barco en el archivo.\n");
    break;
  case ERR_FORMATO_EOF:
    printf("Error: se alcanzó el fin del archivo antes de lo esperado.\n");
    break;
  case ERR_FORMATO_ELEMENTOS:
    printf("Error en el formato de los elementos del barco en el archivo.\n");
    break;
  case ERR_VALIDACION:
    printf("Error de validación de datos.\n");
    break;
  case ERR_MEMORIA:
    printf("Error de memoria.\n");
    break;
  case ERR_COORDENADAS:
    printf("Error: coordenadas del barco fuera de los límites del tablero.\n");
    break;
  default:
    printf("Error desconocido. Código de error: %d\n", codigo_error);
  }

  return codigo_error;
}

/*
 * Pre condiciones: -
 * Post condiciones: Devuelve true si la dirección recibida es válida (N, S, E, O), y false en caso contrario.
 */
bool direccion_es_valida(char direccion) {
  return direccion == NORTE || direccion == SUR || direccion == ESTE || direccion == OESTE;
}

/*
 * Pre condiciones: La coordenada inicial debe ser válida, la dirección debe ser válida, y la cantidad de movimientos debe ser un número positivo.
 * Post condiciones: Devuelve la coordenada resultante de moverse desde la coordenada inicial en la dirección indicada por la cantidad de movimientos especificada.
 */
coordenada_t coordenada_hacia_direccion(coordenada_t coordenada_inicial, char direccion, int cantidad_de_movimientos) {
  coordenada_t coordenada_resultante = coordenada_inicial;

  switch (direccion) {
  case NORTE:
    coordenada_resultante.fila -= cantidad_de_movimientos;
    break;
  case SUR:
    coordenada_resultante.fila += cantidad_de_movimientos;
    break;
  case ESTE:
    coordenada_resultante.columna += cantidad_de_movimientos;
    break;
  case OESTE:
    coordenada_resultante.columna -= cantidad_de_movimientos;
    break;
  }

  return coordenada_resultante;
}

/*
 * Pre condiciones: -
 * Post condiciones: Devuelve true si la coordenada recibida tiene fila y columna entre 0 y 9 (inclusive), y false en caso contrario.
 */
bool coordenada_es_valida(coordenada_t coordenada) {
  return coordenada.fila >= COORD_MIN_INTERNAL && coordenada.fila <= COORD_MAX_INTERNAL &&
         coordenada.columna >= COORD_MIN_INTERNAL && coordenada.columna <= COORD_MAX_INTERNAL;
}

/*
 * Pre condiciones: El vector dinámico debe estar correctamente inicializado.
 * Post condiciones: Devuelve true si la coordenada se encuentra en el vector dinámico, y false en caso contrario.
 */
bool coordenada_esta_en_vector_dinamico(vector_dinamico_coordenada_t vector_dinamico, coordenada_t coordenada) {
  int posicion_actual = 0;
  bool esta_en_vector = false;
  while (!esta_en_vector && posicion_actual < vector_dinamico.cantidad_elementos) {
    if (vector_dinamico.elementos[posicion_actual].fila == coordenada.fila &&
        vector_dinamico.elementos[posicion_actual].columna == coordenada.columna) {
      esta_en_vector = true;
    }
    posicion_actual++;
  }

  return esta_en_vector;
}

/*
 * Pre condiciones: El barco debe tener sus posiciones correctamente inicializadas.
 * Post condiciones: Devuelve true si la coordenada se encuentra entre las posiciones del barco, y false en caso contrario.
 */
bool coordenada_esta_en_barco(coordenada_t coordenada, barco_t barco) {
  int posicion_actual = 0;
  bool esta_en_barco = false;
  while (!esta_en_barco && posicion_actual < barco.largo) {
    if (barco.posiciones[posicion_actual].fila == coordenada.fila &&
        barco.posiciones[posicion_actual].columna == coordenada.columna) {
      esta_en_barco = true;
    }
    posicion_actual++;
  }

  return esta_en_barco;
}

/*
 * Pre condiciones: El arreglo de barcos debe tener sus posiciones correctamente inicializadas.
 * Post condiciones: Devuelve el índice del barco que contiene la coordenada recibida, o NO_ENCONTRADO si ningún barco la contiene.
 */
int indice_barco_con_coordenada(coordenada_t coordenada, barco_t barcos[CANT_BARCOS]) {
  int barco_actual = 0;
  bool esta_en_alguno = false;

  while (!esta_en_alguno && barco_actual < CANT_BARCOS) {
    if (coordenada_esta_en_barco(coordenada, barcos[barco_actual])) {
      esta_en_alguno = true;
    } else {
      barco_actual++;
    }
  }

  if (!esta_en_alguno) {
    return NO_ENCONTRADO;
  }

  return barco_actual;
}

/*
 * Pre condiciones: El barco debe tener sus posiciones correctamente inicializadas, y el vector dinámico debe contener las coordenadas de los disparos recibidos.
 * Post condiciones: Devuelve true si todas las posiciones del barco se encuentran entre los disparos recibidos, y false en caso contrario.
 */
bool barco_esta_hundido(barco_t barco, vector_dinamico_coordenada_t disparos_recibidos) {
  int posicion_actual = 0;
  bool esta_hundido = true;

  while (esta_hundido && posicion_actual < barco.largo) {
    if (!coordenada_esta_en_vector_dinamico(disparos_recibidos, barco.posiciones[posicion_actual])) {
      esta_hundido = false;
    }
    posicion_actual++;
  }

  return esta_hundido;
}

/*
 * Pre condiciones: La coordenada inicial debe ser válida, la dirección debe ser válida, y el largo del barco debe ser un número positivo.
 * Post condiciones: Devuelve true si tanto la coordenada inicial como la coordenada final (calculada a partir de la coordenada inicial,
 * la dirección y el largo) son válidas, y false en caso contrario. Esto implica que el barco se encuentra completamente dentro de los límites del tablero.
 */
bool coordenadas_de_barco_son_validas(coordenada_t coordenada_inicial, int largo, char direccion) {
  coordenada_t coordenada_final = coordenada_hacia_direccion(coordenada_inicial, direccion, largo - 1);

  return coordenada_es_valida(coordenada_inicial) && coordenada_es_valida(coordenada_final);
}

/*
 * Pre condiciones: El barco debe tener su primera posición correctamente inicializada, y la dirección debe ser válida.
 * Post condiciones: Completa el arreglo de posiciones del barco a partir de su primera posición y la dirección, asignando memoria dinámica para el arreglo de posiciones.
 * Devuelve NO_ERR si se completó correctamente, o un código de error específico en caso contrario.
 */
int completar_posicion_barco_mediante_direccion(barco_t *barco, char direccion) {
  unsigned long largo = (unsigned long)barco->largo;

  coordenada_t *nuevas_posiciones = realloc(barco->posiciones, largo * sizeof(coordenada_t));

  if (nuevas_posiciones == NULL) {
    return tirar_error(ERR_MEMORIA, "primer return de completar_posicion_barco_mediante_direccion");
  }

  barco->posiciones = nuevas_posiciones;

  for (int i = 1; i < largo; i++) {
    barco->posiciones[i] = coordenada_hacia_direccion(barco->posiciones[i - 1], direccion, 1);
  }

  return NO_ERR;
}

/*
 * Pre condiciones: El archivo debe estar abierto en modo lectura, el barco debe tener su primera posición correctamente inicializada, y la dirección debe ser válida.
 * Post condiciones: Lee una línea del archivo de barcos y completa la información del barco leído. Devuelve NO_ERR si se leyó correctamente, o un código de error específico en caso contrario.
 */
int leer_linea_archivo_barcos(FILE *archivo_barcos, barco_t *barco_leido, char *direccion_leida) {
  int elementos_obtenidos = fscanf(archivo_barcos,
                                   PATRON_BARCO_EN_ARCHIVO,
                                   &barco_leido->posiciones[0].fila,
                                   &barco_leido->posiciones[0].columna,
                                   direccion_leida,
                                   &barco_leido->largo);

  if (elementos_obtenidos == EOF) {
    return tirar_error(ERR_FORMATO_EOF, "primer return de leer_linea_archivo_barcos");
  }

  if (elementos_obtenidos != 4) {
    return tirar_error(ERR_FORMATO_ELEMENTOS, "segundo return de leer_linea_archivo_barcos");
  }

  return NO_ERR;
}

/*
 * Pre condiciones: El archivo debe estar abierto en modo lectura.
 * Post condiciones: Lee una línea del archivo de barcos, completa la información del barco leído, y asigna memoria dinámica para el arreglo de posiciones del barco.
 * Devuelve NO_ERR si se leyó correctamente, o un código de error específico en caso contrario. En caso de error, libera cualquier memoria asignada antes de retornar.
 */
int cargar_linea_archivo_barcos(FILE *archivo_barcos, barco_t *barco_leido) {
  barco_leido->posiciones = malloc(sizeof(coordenada_t));

  if (barco_leido->posiciones == NULL) {
    return tirar_error(ERR_MEMORIA, "primer return de cargar_linea_archivo_barcos");
  }

  char direccion_leida = '\0';

  int error_lectura = leer_linea_archivo_barcos(archivo_barcos, barco_leido, &direccion_leida);

  if (error_lectura != NO_ERR) {
    free(barco_leido->posiciones);
    return tirar_error(error_lectura, "segundo return de cargar_linea_archivo_barcos");
  }

  if (!direccion_es_valida(direccion_leida)) {
    free(barco_leido->posiciones);
    return tirar_error(ERR_FORMATO_DIR, "tercer return de cargar_linea_archivo_barcos");
  }

  if (!coordenadas_de_barco_son_validas(barco_leido->posiciones[0], barco_leido->largo, direccion_leida)) {
    free(barco_leido->posiciones);
    return tirar_error(ERR_COORDENADAS, "cuarto return de cargar_linea_archivo_barcos");
  }

  int error_completar_posicion = completar_posicion_barco_mediante_direccion(barco_leido, direccion_leida);
  if (error_completar_posicion != NO_ERR) {
    free(barco_leido->posiciones);
    return tirar_error(error_completar_posicion, "quinto return de cargar_linea_archivo_barcos");
  }

  return NO_ERR;
}

/*
 * Pre condiciones: El archivo debe existir y estar en el formato correcto, y el arreglo de barcos debe estar declarado.
 * Post condiciones: Lee el archivo de barcos, completa la información de cada barco, y asigna memoria dinámica para el arreglo de posiciones de cada barco. Devuelve
 * NO_ERR si se cargó correctamente, o un código de error específico en caso contrario. En caso de error, libera cualquier memoria asignada antes de retornar.
 */
int cargar_archivo_barcos(const char *ruta_archivo_barcos, barco_t barcos_jugador[CANT_BARCOS]) {
  FILE *archivo_barcos = fopen(ruta_archivo_barcos, "r");
  if (archivo_barcos == NULL) {
    return tirar_error(ERR_ARCHIVO, "primer return de cargar_archivo_barcos");
  }

  barco_t barco_leido;
  int error_carga_linea = cargar_linea_archivo_barcos(archivo_barcos, &barco_leido);
  int elementos_obtenidos = 0;

  while (error_carga_linea == NO_ERR && elementos_obtenidos < CANT_BARCOS) {
    barcos_jugador[elementos_obtenidos] = barco_leido;

    elementos_obtenidos++;

    error_carga_linea = cargar_linea_archivo_barcos(archivo_barcos, &barco_leido);
  }

  fclose(archivo_barcos);

  if (error_carga_linea != NO_ERR && elementos_obtenidos != CANT_BARCOS) {
    for (int i = 0; i < elementos_obtenidos; i++) {
      free(barcos_jugador[i].posiciones);
    }
    return tirar_error(error_carga_linea, "segundo return de cargar_archivo_barcos");
  }

  return NO_ERR;
}

/*
 * Pre condiciones: El vector dinámico debe ser declarado pero no inicializado.
 * Post condiciones: Inicializa el vector dinámico asignando NULL a su puntero de elementos y 0 a su cantidad de elementos.
 */
void inicializar_verctor_dinamico_coordenada_t(vector_dinamico_coordenada_t *vector_dinamico) {
  vector_dinamico->elementos = NULL;
  vector_dinamico->cantidad_elementos = 0;
}

/*
 * Pre condiciones: El arreglo de barcos fuente debe estar declarado y contener la todos sus valores correctamente inicializados,
 * y el arreglo de barcos destino debe estar declarado pero no inicializado.
 * Post condiciones: Copia la información de los barcos fuente al arreglo de barcos destino.
 */
void copiar_barcos(barco_t barcos_fuente[CANT_BARCOS], barco_t barcos_destino[CANT_BARCOS]) {
  for (int i = 0; i < CANT_BARCOS; i++) {
    barcos_destino[i] = barcos_fuente[i];
  }
}

/*
 * Pre condiciones: Recibe las posiciones de los barcos del jugador (que fueron
 * leidos anteriormente del archivo), todas las posiciones de barcos_jugador
 * deben ser validas.
 * Post condiciones: Crea al jugador inicializando todos los campos del mismo.
 */
jugador_t *jugador_crear(barco_t barcos_jugador[CANT_BARCOS]) {
  jugador_t *jugador = malloc(sizeof(jugador_t));
  jugador->barcos_enemigos_restantes = CANT_BARCOS;
  jugador->barcos_restantes = CANT_BARCOS;
  inicializar_verctor_dinamico_coordenada_t(&jugador->disparos_realizados);
  inicializar_verctor_dinamico_coordenada_t(&jugador->disparos_recibidos);
  copiar_barcos(barcos_jugador, jugador->barcos);

  return jugador;
}

/*
 * Pre condiciones: Jugador debe estar previamente creado con `jugador_crear`.
 * La coordenada recibida debe ser válida.
 * Post condiciones: Registra el disparo recibido por el jugador, agregando la coordenada del disparo al vector dinámico de disparos recibidos del jugador.
 * Devuelve NO_ERR si se registró correctamente, o un código de error específico en caso contrario. En caso de error, libera cualquier memoria asignada antes de retornar.
 */
int registrar_disparo_recibido(jugador_t *jugador, coordenada_t disparo) {
  unsigned long nueva_cantidad_elementos = (unsigned long)(jugador->disparos_recibidos.cantidad_elementos + 1);
  coordenada_t *nuevos_disparos_recibidos = realloc(jugador->disparos_recibidos.elementos,
                                                    nueva_cantidad_elementos * sizeof(coordenada_t));

  if (nuevos_disparos_recibidos == NULL) {
    return tirar_error(ERR_MEMORIA, "primer return de registrar_disparo_recibido");
  }

  jugador->disparos_recibidos.elementos = nuevos_disparos_recibidos;

  jugador->disparos_recibidos.elementos[jugador->disparos_recibidos.cantidad_elementos] = disparo;
  jugador->disparos_recibidos.cantidad_elementos++;

  return NO_ERR;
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
char jugador_recibe_disparo(jugador_t *jugador, int indice_barco_tocado) {
  if (indice_barco_tocado == NO_ENCONTRADO) {
    return AGUA;
  }

  if (barco_esta_hundido(jugador->barcos[indice_barco_tocado], jugador->disparos_recibidos)) {
    jugador->barcos_enemigos_restantes--;
    return HUNDIDO;
  }

  return TOCADO;
}

int lectura_coordenada_desde_entrada(coordenada_t *coordenada_leida) {
  int elementos_obtenidos = scanf(PATRON_COORDENADA_ENTRADA,
                                  &coordenada_leida->fila,
                                  &coordenada_leida->columna);

  if (elementos_obtenidos != 2) {
    return tirar_error(ERR_FORMATO_ELEMENTOS, "primer return de lectura_coordenada_desde_entrada");
  }

  return NO_ERR;
}

/*
 * Pre condiciones: Jugador debe estar previamente creado con `jugador_crear`.
 * Post condiciones: Devuelve la coordenada del disparo del jugador.
 */
coordenada_t jugador_realiza_disparo(jugador_t *jugador) {
  coordenada_t coordenada_disparo;
  bool coordenada_valida = false;

  do {
    coordenada_valida = true;
    int error_lectura = lectura_coordenada_desde_entrada(&coordenada_disparo);

    if (error_lectura != NO_ERR) {
      coordenada_valida = false;
      printf("%s", MENSAJE_DISPARO_ERR_FORMATO);

    } else if (!coordenada_es_valida(coordenada_disparo)) {
      coordenada_valida = false;
      printf("%s", MENSAJE_DISPARO_ERR_COORDENADAS);

    } else if (coordenada_esta_en_vector_dinamico(jugador->disparos_realizados, coordenada_disparo)) {
      coordenada_valida = false;
      printf("%s", MENSAJE_DISPARO_ERR_REPETIDO);
    }

  } while (!coordenada_valida);

  return coordenada_disparo;
}

/*
 * Pre condiciones: Jugador debe estar previamente creado con `jugador_crear`.
 * Post condiciones: Elimina al jugador de la memoria junto con todos sus
 * campos.
 */
void jugador_destruir(jugador_t *jugador) {
  for (int i = 0; i < CANT_BARCOS; i++) {
    free(jugador->barcos[i].posiciones);
  }
  free(jugador->disparos_realizados.elementos);
  free(jugador->disparos_recibidos.elementos);
  free(jugador);
}

void juego_crear(juego_t *juego, barco_t barcos_jugador[CANT_BARCOS]) {
  juego->jugador = jugador_crear(barcos_jugador);
  juego->oponente = oponente_crear(barcos_jugador);
}

void mostrar_barcos(barco_t barcos_jugador[CANT_BARCOS]) {
  for (int i = 0; i < CANT_BARCOS; i++) {
    printf("Barco %d:\n", i + 1);
    printf("  Largo: %d\n", barcos_jugador[i].largo);
    printf("  Posiciones:\n");
    for (int j = 0; j < barcos_jugador[i].largo; j++) {
      printf("    Fila: %d, Columna: %d\n", barcos_jugador[i].posiciones[j].fila, barcos_jugador[i].posiciones[j].columna);
    }
  }
}

int main(int argc, char *argv[]) {
  if (argc != CANT_ARGUMENTOS) {
    return tirar_error(ERR_ARGS, "primer return de main");
  }

  const char *RUTA_ARCHIVO_BARCOS = argv[INDICE_DE_ARG_ARCHIVO_BARCOS];
  const char *RUTA_ARCHIVO_REPORTE = argv[INDICE_DE_ARG_ARCHIVO_REPORTE];

  barco_t barcos_jugador[CANT_BARCOS];

  int retorno_carga_de_barcos = cargar_archivo_barcos(RUTA_ARCHIVO_BARCOS, barcos_jugador);

  if (retorno_carga_de_barcos != NO_ERR) {
    return tirar_error(retorno_carga_de_barcos, "segundo return de main");
  }

  juego_t juego;
  juego_crear(&juego, barcos_jugador);

  mostrar_barcos(barcos_jugador);

  system("bash -c \"read -n 1 -s -r -p \\\"Presione cualquier tecla para continuar...\\\"\"");

  return NO_ERR;
}
