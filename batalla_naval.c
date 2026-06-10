#include "oponente.h"
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SEPARADOR_CSV ";"
#define SEPARADOR_COORDENADAS ";"

#define ANSI_NEGRO "\x1b[90m"
#define ANSI_ROJO "\x1b[91m"
#define ANSI_VERDE "\x1b[92m"
#define ANSI_AMARILLO "\x1b[93m"
#define ANSI_AZUL "\x1b[94m"
#define ANSI_MAGENTA "\x1b[95m"
#define ANSI_CYAN "\x1b[96m"
#define ANSI_BLANCO "\x1b[97m"
#define ANSI_RESET "\x1b[0m"

const int TABLERO_TAM = 10;
const int TABLERO_FILAS = TABLERO_TAM;
const int TABLERO_COLUMNAS = TABLERO_TAM;
const int COORD_MIN_INTERNAL = 0;
const int COORD_MAX_INTERNAL = (TABLERO_TAM - 1);
const int OFFSET_COORD_INTERACCION_USUARIO = 1;

enum largo_barcos {
  LARGO_BARCO_LARGO_5 = 5,
  LARGO_BARCO_LARGO_4 = 4,
  LARGO_BARCO_LARGO_3 = 3,
  LARGO_BARCO_LARGO_2 = 2,
};

const int CANT_BARCOS_LARGO_5 = 1;
const int CANT_BARCOS_LARGO_4 = 1;
const int CANT_BARCOS_LARGO_3 = 2;
const int CANT_BARCOS_LARGO_2 = 1;

const int INDICE_NO_ENCONTRADO = -1;

const char *REPRESENTACION_AGUA = "🌊";
const char *REPRESENTACION_TOCADO = "🔥";
const char *REPRESENTACION_HUNDIDO = "💥";
const char *REPRESENTACION_DESCONOCIDO = "❓";
const char *REPRESENTACION_BARCO = "🚢";

const char *FORMATO_SCAN_BARCO_EN_ARCHIVO = " %d " SEPARADOR_CSV " %d " SEPARADOR_CSV " %c " SEPARADOR_CSV " %d \n";
const char *FORMATO_SCAN_COORDENADA_ENTRADA = " %d " SEPARADOR_COORDENADAS " %d";
const char *FORMATO_PRINT_REPORTE = "Balas aliadas acertadas: %d\n"
                                    "Balas aliadas erradas: %d\n"
                                    "Balas enemigas acertadas: %d\n"
                                    "Balas enemigas erradas: %d\n"
                                    "Barcos enemigos hundidos: %d\n"
                                    "Barcos aliados sobrevivientes: %d\n";

const int CANT_ARGUMENTOS = 3;
const char *MENSAJE_BIENVENIDA =
    "\n" ANSI_CYAN "================================================================================================="
    "\n" ANSI_RESET ANSI_AZUL
    "                             ⚓ ¡SISTEMA DE COMBATE NAVAL ACTIVADO! ⚓\n" ANSI_RESET ANSI_CYAN
    "================================================================================================="
    "\n" ANSI_RESET ANSI_BLANCO "                     Radar en línea. Cuadrícula táctica establecida en " ANSI_AMARILLO
    "10x10" ANSI_BLANCO ".\n"
    "       Misión: Rastrear y erradicar los navíos del oponente antes de sufrir bajas críticas.\n"
    "               Protocolo de artillería: Ingrese " ANSI_VERDE "<fila>;<columna>" ANSI_BLANCO
    " (Límites: " ANSI_AMARILLO "1 a 10" ANSI_BLANCO ").\n" ANSI_MAGENTA
    "                      ¡Comandante, el destino de la flota está en sus manos!\n\n" ANSI_RESET;

const char *MENSAJE_DISPARO =
    ANSI_VERDE ">> " ANSI_BLANCO "Sistemas de armas listos. Ingrese coordenadas de impacto (" ANSI_CYAN
               "<fila>;<columna>" ANSI_BLANCO "): " ANSI_RESET;

const char *MENSAJE_DISPARO_ERR_COORDENADAS =
    ANSI_ROJO "  [!] ERROR TÁCTICO: " ANSI_AMARILLO
              "Las coordenadas están fuera del alcance del radar (Deben ser entre 1 y 10).\n" ANSI_RESET;

const char *MENSAJE_DISPARO_ERR_FORMATO =
    ANSI_ROJO "[!] FALLO DE TELEMETRÍA: " ANSI_AMARILLO
              "Datos corruptos. El sistema requiere el formato exacto: " ANSI_CYAN "<fila>;<columna>\n" ANSI_RESET;

const char *MENSAJE_DISPARO_ERR_REPETIDO =
    ANSI_AMARILLO "     [!] AVISO: " ANSI_BLANCO
                  "Ese sector ya fue bombardeado previamente. Reajuste la puntería, Comandante.\n" ANSI_RESET;

const char *MENSAJE_ERR_ARGS =
    ANSI_ROJO "Error fatal de inicialización.\n" ANSI_RESET ANSI_BLANCO "Secuencia de arranque correcta: " ANSI_VERDE
              "./batalla_naval " ANSI_CYAN "<archivo_barcos> <archivo_reporte>\n" ANSI_RESET;
const char *const MENSAJE_ERR_ARCHIVO_BARCOS =
    ANSI_ROJO "Error de Archivo:" ANSI_RESET " al abrir o leer el archivo de barcos.\n";
const char *const MENSAJE_ERR_ARCHIVO_REPORTE =
    ANSI_ROJO "Error de Archivo:" ANSI_RESET " al crear o escribir en el archivo de reporte.\n";
const char *const MENSAJE_ERR_MEMORIA =
    ANSI_ROJO "Error Fatal:" ANSI_RESET " de memoria. No se pudo asignar espacio.\n";
const char *const MENSAJE_ERR_DESCONOCIDO = ANSI_ROJO "Error Crítico:" ANSI_RESET " código de error desconocido.\n";
const char *const MENSAJE_ERR_FORMATO_DIRECCION =
    ANSI_CYAN "Error de Formato:" ANSI_RESET " dirección del barco inválida en el archivo.\n";
const char *const MENSAJE_ERR_FORMATO_ELEMENTOS =
    ANSI_CYAN "Error de Formato:" ANSI_RESET " los elementos del barco no coinciden con la estructura esperada.\n";
const char *const MENSAJE_ERR_FORMATO_EOF =
    ANSI_CYAN "Error de Formato:" ANSI_RESET " se alcanzó el fin del archivo (EOF) antes de lo esperado.\n";
const char *const MENSAJE_ERR_COORDENADAS =
    ANSI_AMARILLO "Error de Validación:" ANSI_RESET " coordenadas del barco fuera de los límites del tablero.\n";
const char *const MENSAJE_ERR_VALIDACION_BARCOS_SE_PISAN =
    ANSI_AMARILLO "Error de Validación:" ANSI_RESET " los barcos se pisan o superponen entre sí.\n";
const char *const MENSAJE_ERR_VALIDACION_LARGO_BARCO_INVALIDO =
    ANSI_AMARILLO "Error de Validación:" ANSI_RESET " largo de barco inválido.\n";
const char *const MENSAJE_ERR_VALIDACION_EXCESO_BARCOS_LARGO_2 =
    ANSI_AMARILLO "Error de Validación:" ANSI_RESET " exceso de barcos de largo 2.\n";
const char *const MENSAJE_ERR_VALIDACION_EXCESO_BARCOS_LARGO_3 =
    ANSI_AMARILLO "Error de Validación:" ANSI_RESET " exceso de barcos de largo 3.\n";
const char *const MENSAJE_ERR_VALIDACION_EXCESO_BARCOS_LARGO_4 =
    ANSI_AMARILLO "Error de Validación:" ANSI_RESET " exceso de barcos de largo 4.\n";
const char *const MENSAJE_ERR_VALIDACION_EXCESO_BARCOS_LARGO_5 =
    ANSI_AMARILLO "Error de Validación:" ANSI_RESET " exceso de barcos de largo 5.\n";

const char *FORMATO_CASILLA_JUGADOR = " %s";
const char *MENSAJE_TABLERO_FIN_DE_LINEA_JUGADOR = "\n";
const char *MENSAJE_TABLERO_FIN_DE_TABLERO_JUGADOR = "\n";
const char *MENSAJE_TABLERO_LATERAL_JUGADOR = "%d ";
const char *MENSAJE_TABLERO_LATERAL_JUGADOR_ESPACIO = " ";
const char *MENSAJE_TABLERO_TOPE_JUGADOR = "Tablero del jugador:\n    1  2  3  4  5  6  7  8  9 10\n";
const char *FORMATO_CASILLA_OPONENTE = " %s";
const char *MENSAJE_TABLERO_FIN_DE_LINEA_OPONENTE = "\n";
const char *MENSAJE_TABLERO_FIN_DE_TABLERO_OPONENTE = "\n";
const char *MENSAJE_TABLERO_LATERAL_OPONENTE = "%d ";
const char *MENSAJE_TABLERO_LATERAL_OPONENTE_ESPACIO = " ";
const char *MENSAJE_TABLERO_TOPE_OPONENTE = "Tablero del oponente:\n    1  2  3  4  5  6  7  8  9 10\n";

const char *MENSAJE_RESULTADO_DISPARO_JUGADOR =
    ANSI_VERDE "  [>] REPORTE DE ARTILLERÍA ALIADA: " ANSI_BLANCO "Impacto en sector " ANSI_CYAN "(%d;%d)" ANSI_BLANCO
               " - Evaluación: " ANSI_AMARILLO "%c\n" ANSI_RESET;

const char *MENSAJE_RESULTADO_DISPARO_OPONENTE =
    ANSI_ROJO "  [!] ALERTA DE FUEGO ENEMIGO:      " ANSI_BLANCO "Impacto en sector " ANSI_CYAN "(%d;%d)" ANSI_BLANCO
              " - Evaluación: " ANSI_AMARILLO "%c\n" ANSI_RESET;

const char *MENSAJE_FIN_JUEGO_GANADOR_JUGADOR = ANSI_VERDE
    "=============================================================================================="
    "\n" ANSI_RESET ANSI_VERDE "                             🎉 ¡VICTORIA NAVAL ALCANZADA! 🎉\n" ANSI_RESET ANSI_VERDE
    "==============================================================================================\n" ANSI_RESET;
const char *MENSAJE_FIN_JUEGO_GANADOR_OPONENTE = ANSI_ROJO
    "=============================================================================================="
    "\n" ANSI_RESET ANSI_ROJO "                             💀 DERROTA NAVAL INMINENTE 💀\n" ANSI_RESET ANSI_ROJO
    "==============================================================================================\n" ANSI_RESET;

const int INDICE_DE_ARG_ARCHIVO_BARCOS = 1;
const int INDICE_DE_ARG_ARCHIVO_REPORTE = 2;

enum direcciones { NORTE = 'N', SUR = 'S', ESTE = 'E', OESTE = 'O' };

enum estados_mapa { AGUA = 'A', TOCADO = 'T', HUNDIDO = 'H' };

enum estado_juego { JUEGO_EN_CURSO = 0, GANO_EL_JUGADOR = 1, GANO_EL_OPONENTE = -1 };

enum turno { TURNO_JUGADOR = 0, TURNO_OPONENTE = 1 };

const int PRIMER_TURNO = TURNO_JUGADOR;

typedef enum {
  NO_ERR = 0,
  ERR_ARCHIVO_BARCOS = -1,
  ERR_ARCHIVO_REPORTE = -2,
  ERR_ARGS = -3,
  ERR_COORDENADAS = -4,
  ERR_FORMATO_DIRECCION = -5,
  ERR_FORMATO_ELEMENTOS = -6,
  ERR_FORMATO_EOF = -7,
  ERR_MEMORIA = -8,
  ERR_VALIDACION_BARCOS_SE_PISAN = -9,
  ERR_VALIDACION_EXCESO_BARCOS_LARGO_2 = -10,
  ERR_VALIDACION_EXCESO_BARCOS_LARGO_3 = -11,
  ERR_VALIDACION_EXCESO_BARCOS_LARGO_4 = -12,
  ERR_VALIDACION_EXCESO_BARCOS_LARGO_5 = -13,
  ERR_VALIDACION_LARGO_BARCO_INVALIDO = -14,
} codigo_error_t;

typedef struct disparo_y_resultado {
  coordenada_t disparo;
  char resultado;
} disparo_y_resultado_t;

typedef struct vector_dinamico_disparo_y_resultado {
  disparo_y_resultado_t *elementos;
  int cant_elementos;
} vector_dinamico_disparo_y_resultado_t;

typedef struct vector_dinamico_coordenada {
  coordenada_t *elementos;
  int cant_elementos;
} vector_dinamico_coordenada_t;

typedef struct reporte {
  int balas_aliadas_acertadas;
  int balas_aliadas_erradas;
  int balas_enemigas_acertadas;
  int balas_enemigas_erradas;
  int barcos_enemigos_hundidos;
  int barcos_aliados_sobrevivientes;
} reporte_t;

typedef struct flota {
  int cant_barcos_largo_5;
  int cant_barcos_largo_4;
  int cant_barcos_largo_3;
  int cant_barcos_largo_2;
} flota_t;

typedef struct jugador {
  barco_t barcos[CANT_BARCOS];
  vector_dinamico_disparo_y_resultado_t disparos_realizados;
  vector_dinamico_coordenada_t disparos_recibidos;
} jugador_t;

typedef struct juego {
  jugador_t *jugador;
  oponente_t *oponente;
  reporte_t *reporte;
} juego_t;

/*
 * Pre condiciones: Recibe un código de error específico.
 * Post condiciones: Imprime un mensaje de error detallado correspondiente al código de error recibido, junto con el
 * código de error. Devuelve el mismo código de error recibido como parámetro.
 */
codigo_error_t tirar_error(codigo_error_t codigo_error) {
  if (codigo_error == NO_ERR) {
    return NO_ERR;
  }

  const char *mensaje_a_imprimir = NULL;

  switch (codigo_error) {
  case ERR_ARCHIVO_BARCOS:
    mensaje_a_imprimir = MENSAJE_ERR_ARCHIVO_BARCOS;
    break;
  case ERR_ARCHIVO_REPORTE:
    mensaje_a_imprimir = MENSAJE_ERR_ARCHIVO_REPORTE;
    break;
  case ERR_ARGS:
    mensaje_a_imprimir = MENSAJE_ERR_ARGS;
    break;
  case ERR_COORDENADAS:
    mensaje_a_imprimir = MENSAJE_ERR_COORDENADAS;
    break;
  case ERR_FORMATO_DIRECCION:
    mensaje_a_imprimir = MENSAJE_ERR_FORMATO_DIRECCION;
    break;
  case ERR_FORMATO_ELEMENTOS:
    mensaje_a_imprimir = MENSAJE_ERR_FORMATO_ELEMENTOS;
    break;
  case ERR_FORMATO_EOF:
    mensaje_a_imprimir = MENSAJE_ERR_FORMATO_EOF;
    break;
  case ERR_MEMORIA:
    mensaje_a_imprimir = MENSAJE_ERR_MEMORIA;
    break;
  case ERR_VALIDACION_BARCOS_SE_PISAN:
    mensaje_a_imprimir = MENSAJE_ERR_VALIDACION_BARCOS_SE_PISAN;
    break;
  case ERR_VALIDACION_EXCESO_BARCOS_LARGO_2:
    mensaje_a_imprimir = MENSAJE_ERR_VALIDACION_EXCESO_BARCOS_LARGO_2;
    break;
  case ERR_VALIDACION_EXCESO_BARCOS_LARGO_3:
    mensaje_a_imprimir = MENSAJE_ERR_VALIDACION_EXCESO_BARCOS_LARGO_3;
    break;
  case ERR_VALIDACION_EXCESO_BARCOS_LARGO_4:
    mensaje_a_imprimir = MENSAJE_ERR_VALIDACION_EXCESO_BARCOS_LARGO_4;
    break;
  case ERR_VALIDACION_EXCESO_BARCOS_LARGO_5:
    mensaje_a_imprimir = MENSAJE_ERR_VALIDACION_EXCESO_BARCOS_LARGO_5;
    break;
  case ERR_VALIDACION_LARGO_BARCO_INVALIDO:
    mensaje_a_imprimir = MENSAJE_ERR_VALIDACION_LARGO_BARCO_INVALIDO;
    break;
  default:
    mensaje_a_imprimir = MENSAJE_ERR_DESCONOCIDO;
    break;
  }

  printf("%s", mensaje_a_imprimir);
  printf("Codigo de error: %d\n", codigo_error);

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
 * Pre condiciones: -
 * Post condiciones: Devuelve true si la coordenada recibida tiene fila y columna entre 1 y 10 (inclusive), y false en
 * caso contrario.
 */
bool coordenada_es_valida(coordenada_t coordenada) {
  return coordenada.fila >= COORD_MIN_INTERNAL && coordenada.fila <= COORD_MAX_INTERNAL &&
         coordenada.columna >= COORD_MIN_INTERNAL && coordenada.columna <= COORD_MAX_INTERNAL;
}

/*
 * Pre condiciones: El barco debe tener sus posiciones correctamente inicializadas.
 * Post condiciones: Devuelve true si la coordenada se encuentra entre las posiciones del barco, y false en caso
 * contrario.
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
 * Post condiciones: Devuelve el índice del barco que contiene la coordenada recibida, o NO_ENCONTRADO si ningún barco
 * la contiene.
 */
int indice_de_barco_con_coordenada(coordenada_t coordenada, barco_t barcos[CANT_BARCOS]) {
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
    return INDICE_NO_ENCONTRADO;
  }

  return barco_actual;
}

/*
 * Pre condiciones: El vector dinámico debe estar correctamente inicializado, y la coordenada recibida debe ser válida.
 * Post condiciones: Devuelve true si la coordenada se encuentra en el vector dinámico de disparos realizados, y false
 * en caso contrario.
 */
int indice_de_coordenada_en_disparo_y_resultado(vector_dinamico_disparo_y_resultado_t vector_dinamico,
                                                coordenada_t coordenada) {
  int posicion_actual = 0;
  bool esta_en_vector = false;

  while (!esta_en_vector && posicion_actual < vector_dinamico.cant_elementos) {
    if (vector_dinamico.elementos[posicion_actual].disparo.fila == coordenada.fila &&
        vector_dinamico.elementos[posicion_actual].disparo.columna == coordenada.columna) {
      esta_en_vector = true;
    } else {
      posicion_actual++;
    }
  }

  if (!esta_en_vector) {
    return INDICE_NO_ENCONTRADO;
  }

  return posicion_actual;
}

/*
 * Pre condiciones: El vector dinámico debe estar correctamente inicializado.
 * Post condiciones: Devuelve true si la coordenada se encuentra en el vector dinámico, y false en caso contrario.
 */
bool coordenada_esta_en_vector_dinamico(vector_dinamico_coordenada_t vector_dinamico, coordenada_t coordenada) {
  int posicion_actual = 0;
  bool esta_en_vector = false;

  while (!esta_en_vector && posicion_actual < vector_dinamico.cant_elementos) {
    if (vector_dinamico.elementos[posicion_actual].fila == coordenada.fila &&
        vector_dinamico.elementos[posicion_actual].columna == coordenada.columna) {
      esta_en_vector = true;
    }
    posicion_actual++;
  }

  return esta_en_vector;
}

/*
 * Pre condiciones: El vector dinámico debe estar correctamente inicializado, y la coordenada recibida debe ser válida.
 * Post condiciones: Devuelve true si la coordenada se encuentra en el vector dinámico de disparos realizados, y false
 * en caso contrario.
 */
bool coordenada_esta_en_disparo_y_resultado(vector_dinamico_disparo_y_resultado_t vector_dinamico,
                                            coordenada_t coordenada) {
  return indice_de_coordenada_en_disparo_y_resultado(vector_dinamico, coordenada) != INDICE_NO_ENCONTRADO;
}

/*
 * Pre condiciones: El barco debe tener sus posiciones correctamente inicializadas, y el vector dinámico debe contener
 * las coordenadas de los disparos recibidos.
 * Post condiciones: Devuelve true si todas las posiciones del barco se encuentran entre los disparos recibidos, y false
 * en caso contrario.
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
 * Pre condiciones: La coordenada inicial debe ser válida, la dirección debe ser válida, y la cantidad de movimientos
 * debe ser un número positivo.
 * Post condiciones: Devuelve la coordenada resultante de moverse desde la coordenada inicial en la dirección indicada
 * por la cantidad de movimientos especificada.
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
 * Pre condiciones: La coordenada inicial debe ser válida, la dirección debe ser válida, y el largo del barco debe ser
 * un número positivo.
 * Post condiciones: Devuelve true si tanto la coordenada inicial como la coordenada final (calculada a partir de la
 * coordenada inicial, la dirección y el largo) son válidas, y false en caso contrario. Esto implica que el barco se
 * encuentra completamente dentro de los límites del tablero.
 */
bool coordenadas_de_barco_son_validas(coordenada_t coordenada_inicial, int largo, char direccion) {
  coordenada_t coordenada_final = coordenada_hacia_direccion(coordenada_inicial, direccion, largo - 1);

  return coordenada_es_valida(coordenada_inicial) && coordenada_es_valida(coordenada_final);
}

/*
 * Pre condiciones: El barco nuevo debe tener sus posiciones correctamente inicializadas, y el arreglo de barcos
 * debe contener las posiciones de los barcos ya cargados.
 * Post condiciones: Devuelve true si el barco nuevo choca (es decir, comparte al menos una coordenada) con alguno de
 * los barcos existentes, y false en caso contrario.
 */
bool nuevo_barco_choca_con_barcos_existentes(barco_t nuevo_barco, barco_t barcos[CANT_BARCOS], int tope_barcos) {
  bool choca = false;
  int indice_barco_actual = 0;

  while (!choca && indice_barco_actual < tope_barcos) {
    barco_t barco_actual = barcos[indice_barco_actual];
    int posicion_actual_barco = 0;

    while (!choca && posicion_actual_barco < barco_actual.largo) {
      if (coordenada_esta_en_barco(barco_actual.posiciones[posicion_actual_barco], nuevo_barco)) {
        choca = true;
      }

      posicion_actual_barco++;
    }

    indice_barco_actual++;
  }

  return choca;
}

/*
 * Pre condiciones: El barco debe tener su largo correctamente inicializado, y la flota debe tener la cantidad de barcos
 * por largo correctamente inicializada.
 * Post condiciones: Agrega el barco a la flota incrementando la cantidad de barcos del largo correspondiente. Devuelve
 * NO_ERR si se agregó correctamente, o un código de error específico en caso contrario. En caso de error, la flota
 * permanece sin cambios.
 */
codigo_error_t agregar_barco_a_flota(barco_t *nuevo_barco, flota_t *flota) {
  switch (nuevo_barco->largo) {
  case LARGO_BARCO_LARGO_5:

    if (flota->cant_barcos_largo_5 >= CANT_BARCOS_LARGO_5) {
      return ERR_VALIDACION_EXCESO_BARCOS_LARGO_5;
    }

    flota->cant_barcos_largo_5++;

    return NO_ERR;

  case LARGO_BARCO_LARGO_4:

    if (flota->cant_barcos_largo_4 >= CANT_BARCOS_LARGO_4) {
      return ERR_VALIDACION_EXCESO_BARCOS_LARGO_4;
    }

    flota->cant_barcos_largo_4++;

    return NO_ERR;

  case LARGO_BARCO_LARGO_3:

    if (flota->cant_barcos_largo_3 >= CANT_BARCOS_LARGO_3) {
      return ERR_VALIDACION_EXCESO_BARCOS_LARGO_3;
    }

    flota->cant_barcos_largo_3++;

    return NO_ERR;

  case LARGO_BARCO_LARGO_2:

    if (flota->cant_barcos_largo_2 >= CANT_BARCOS_LARGO_2) {
      return ERR_VALIDACION_EXCESO_BARCOS_LARGO_2;
    }

    flota->cant_barcos_largo_2++;

    return NO_ERR;

  default:
    return ERR_VALIDACION_LARGO_BARCO_INVALIDO;
  }
}

/*
 * Pre condiciones: El barco debe tener su primera posición correctamente inicializada, y la dirección debe ser válida.
 * Post condiciones: Completa el arreglo de posiciones del barco a partir de su primera posición y la dirección,
 * asignando memoria dinámica para el arreglo de posiciones. Devuelve NO_ERR si se completó correctamente, o un código
 * de error específico en caso contrario.
 */
codigo_error_t completar_posicion_barco_mediante_direccion(barco_t *barco, char direccion) {
  unsigned long largo = (unsigned long)barco->largo;

  coordenada_t *nuevas_posiciones = realloc(barco->posiciones, largo * sizeof(coordenada_t));

  if (nuevas_posiciones == NULL) {
    return ERR_MEMORIA;
  }

  barco->posiciones = nuevas_posiciones;

  for (int i = 1; i < largo; i++) {
    barco->posiciones[i] = coordenada_hacia_direccion(barco->posiciones[i - 1], direccion, 1);
  }

  return NO_ERR;
}

/*
 * Pre condiciones: El archivo debe estar abierto en modo lectura, el barco debe tener su primera posición correctamente
 * inicializada, y la dirección debe ser válida.
 * Post condiciones: Lee una línea del archivo de barcos y completa la información del barco leído. Devuelve NO_ERR si
 * se leyó correctamente, o un código de error específico en caso contrario.
 */
codigo_error_t leer_linea_archivo_barcos(FILE *archivo_barcos, barco_t *barco_leido, char *direccion_leida) {
  int elementos_obtenidos = fscanf(archivo_barcos, FORMATO_SCAN_BARCO_EN_ARCHIVO, &barco_leido->posiciones[0].fila,
                                   &barco_leido->posiciones[0].columna, direccion_leida, &barco_leido->largo);

  if (elementos_obtenidos == EOF) {
    return ERR_FORMATO_EOF;
  }

  if (elementos_obtenidos != 4) {
    return ERR_FORMATO_ELEMENTOS;
  }

  barco_leido->posiciones[0].fila -= OFFSET_COORD_INTERACCION_USUARIO;
  barco_leido->posiciones[0].columna -= OFFSET_COORD_INTERACCION_USUARIO;

  return NO_ERR;
}

/*
 * Pre condiciones: El archivo debe estar abierto en modo lectura.
 * Post condiciones: Lee una línea del archivo de barcos, completa la información del barco leído, y asigna memoria
 * dinámica para el arreglo de posiciones del barco. Devuelve NO_ERR si se leyó correctamente, o un código de error
 * específico en caso contrario. En caso de error, libera cualquier memoria asignada antes de retornar.
 */
codigo_error_t cargar_linea_archivo_barcos(FILE *archivo_barcos, barco_t *barco_leido) {
  barco_leido->posiciones = malloc(sizeof(coordenada_t));

  if (barco_leido->posiciones == NULL) {
    return ERR_MEMORIA;
  }

  char direccion_leida = '\0';

  codigo_error_t error_lectura = leer_linea_archivo_barcos(archivo_barcos, barco_leido, &direccion_leida);

  if (error_lectura != NO_ERR) {
    free(barco_leido->posiciones);
    return error_lectura;
  }

  if (!direccion_es_valida(direccion_leida)) {
    free(barco_leido->posiciones);
    return ERR_FORMATO_DIRECCION;
  }

  if (!coordenadas_de_barco_son_validas(barco_leido->posiciones[0], barco_leido->largo, direccion_leida)) {
    free(barco_leido->posiciones);
    return ERR_COORDENADAS;
  }

  codigo_error_t error_completar_posicion = completar_posicion_barco_mediante_direccion(barco_leido, direccion_leida);
  if (error_completar_posicion != NO_ERR) {
    free(barco_leido->posiciones);
    return error_completar_posicion;
  }

  return NO_ERR;
}

/*
 * Pre condiciones: -
 * Post condiciones: Inicializa la flota asignando 0 a la cantidad de barcos de cada largo.
 */
void inicializar_flota(flota_t *flota) {
  flota->cant_barcos_largo_5 = 0;
  flota->cant_barcos_largo_4 = 0;
  flota->cant_barcos_largo_3 = 0;
  flota->cant_barcos_largo_2 = 0;
}

/*
 * Pre condiciones: El barco nuevo debe tener su información correctamente inicializada, el arreglo de barcos del
 * jugador debe contener la información de los barcos ya cargados, el tope de barcos del jugador debe indicar la
 * cantidad de barcos ya cargados, y la flota debe tener la cantidad de barcos por largo correctamente inicializada.
 * Post condiciones: Agrega el barco nuevo al arreglo de barcos del jugador y a la flota. Devuelve NO_ERR si se agregó
 * correctamente, o un código de error específico en caso contrario. En caso de error, el arreglo de barcos del
 * jugador y la flota permanecen sin cambios.
 */
codigo_error_t agregar_barco(barco_t *nuevo_barco, barco_t barcos_jugador[CANT_BARCOS], int *tope_barcos_jugador,
                             flota_t *flota) {
  if (nuevo_barco_choca_con_barcos_existentes(*nuevo_barco, barcos_jugador, *tope_barcos_jugador)) {
    return ERR_VALIDACION_BARCOS_SE_PISAN;
  }

  codigo_error_t error_agregar_a_flota = agregar_barco_a_flota(nuevo_barco, flota);
  if (error_agregar_a_flota != NO_ERR) {
    return error_agregar_a_flota;
  }

  barcos_jugador[*tope_barcos_jugador] = *nuevo_barco;
  (*tope_barcos_jugador)++;

  return NO_ERR;
}

/*
 * Pre condiciones: El archivo debe existir y estar en el formato correcto, y el arreglo de barcos debe estar
 * declarado. Post condiciones: Lee el archivo de barcos, completa la información de cada barco, y asigna memoria
 * dinámica para el arreglo de posiciones de cada barco. Devuelve NO_ERR si se cargó correctamente, o un código de
 * error específico en caso contrario. En caso de error, libera cualquier memoria asignada antes de retornar.
 */
codigo_error_t cargar_archivo_barcos(const char *ruta_archivo_barcos, barco_t barcos_jugador[CANT_BARCOS]) {
  FILE *archivo_barcos = fopen(ruta_archivo_barcos, "r");
  if (archivo_barcos == NULL) {
    return ERR_ARCHIVO_BARCOS;
  }

  flota_t flota;
  inicializar_flota(&flota);
  barco_t barco_leido;
  int elementos_obtenidos = 0;
  codigo_error_t ultimo_error = NO_ERR;

  while (ultimo_error == NO_ERR && elementos_obtenidos < CANT_BARCOS) {
    ultimo_error = cargar_linea_archivo_barcos(archivo_barcos, &barco_leido);

    if (ultimo_error == NO_ERR) {
      ultimo_error = agregar_barco(&barco_leido, barcos_jugador, &elementos_obtenidos, &flota);
      if (ultimo_error != NO_ERR) {
        free(barco_leido.posiciones);
      }
    }
  }

  fclose(archivo_barcos);

  if (ultimo_error != NO_ERR && elementos_obtenidos != CANT_BARCOS) {
    for (int i = 0; i < elementos_obtenidos; i++) {
      free(barcos_jugador[i].posiciones);
    }
    return ultimo_error;
  }

  return NO_ERR;
}

/*
 * Pre condiciones: -
 * Post condiciones: Inicializa el reporte asignando 0 a todas sus métricas, excepto barcos_aliados_sobrevivientes que
 * se inicializa con la cantidad total de barcos. Devuelve un puntero al reporte inicializado, o NULL en caso de error
 * de memoria.
 */
reporte_t *inicializar_reporte() {
  reporte_t *reporte = malloc(sizeof(reporte_t));
  if (reporte == NULL) {
    return NULL;
  }
  reporte->balas_aliadas_acertadas = 0;
  reporte->balas_aliadas_erradas = 0;
  reporte->balas_enemigas_acertadas = 0;
  reporte->balas_enemigas_erradas = 0;
  reporte->barcos_enemigos_hundidos = 0;
  reporte->barcos_aliados_sobrevivientes = CANT_BARCOS;

  return reporte;
}

/*
 * Pre condiciones: El vector dinámico debe ser declarado pero no inicializado.
 * Post condiciones: Inicializa el vector dinámico asignando NULL a su puntero de elementos y 0 a su cantidad de
 * elementos.
 */
void inicializar_verctor_dinamico_disparo_y_resultado_t(vector_dinamico_disparo_y_resultado_t *vector_dinamico) {
  vector_dinamico->elementos = NULL;
  vector_dinamico->cant_elementos = 0;
}

/*
 * Pre condiciones: El vector dinámico debe ser declarado pero no inicializado.
 * Post condiciones: Inicializa el vector dinámico asignando NULL a su puntero de elementos y 0 a su cantidad de
 * elementos.
 */
void inicializar_verctor_dinamico_coordenada_t(vector_dinamico_coordenada_t *vector_dinamico) {
  vector_dinamico->elementos = NULL;
  vector_dinamico->cant_elementos = 0;
}

/*
 * Pre condiciones: El arreglo de barcos fuente debe tener sus posiciones correctamente inicializadas.
 * Post condiciones: Copia el arreglo de barcos fuente al arreglo de barcos destino, asignando memoria dinámica para
 * el arreglo de posiciones de cada barco. Devuelve NO_ERR si se copió correctamente, o un código de error específico
 * en caso contrario. En caso de error, libera cualquier memoria asignada antes de retornar.
 */
codigo_error_t copiar_barcos(barco_t barcos_fuente[CANT_BARCOS], barco_t barcos_destino[CANT_BARCOS]) {
  codigo_error_t ultimo_error = NO_ERR;
  int indice_barco = 0;

  while (ultimo_error == NO_ERR && indice_barco < CANT_BARCOS) {
    barco_t barco_fuente = barcos_fuente[indice_barco];
    barco_t barco_destino;

    barco_destino.largo = barco_fuente.largo;
    barco_destino.posiciones = malloc((unsigned long)barco_destino.largo * sizeof(coordenada_t));

    if (barco_destino.posiciones == NULL) {
      for (int i = 0; i < indice_barco; i++) {
        free(barcos_destino[i].posiciones);
      }
      ultimo_error = ERR_MEMORIA;

    } else {
      for (int i = 0; i < barco_destino.largo; i++) {
        barco_destino.posiciones[i] = barco_fuente.posiciones[i];
      }

      barcos_destino[indice_barco] = barco_destino;
      indice_barco++;
    }
  }

  return ultimo_error;
}

/*
 * Pre condiciones: Recibe las posiciones de los barcos del jugador (que fueron
 * leidos anteriormente del archivo), todas las posiciones de barcos_jugador
 * deben ser validas.
 * Post condiciones: Crea al jugador inicializando todos los campos del mismo.
 * En caso de error, libera cualquier memoria asignada antes de retornar y retorna
 * NULL.
 */
jugador_t *jugador_crear(barco_t barcos_jugador[CANT_BARCOS]) {
  jugador_t *jugador = malloc(sizeof(jugador_t));
  inicializar_verctor_dinamico_disparo_y_resultado_t(&jugador->disparos_realizados);
  inicializar_verctor_dinamico_coordenada_t(&jugador->disparos_recibidos);

  codigo_error_t error_al_copiar_barcos = copiar_barcos(barcos_jugador, jugador->barcos);
  if (error_al_copiar_barcos != NO_ERR) {
    free(jugador);
    return NULL;
  }

  return jugador;
}

/*
 * Pre condiciones: Recibe las posiciones de los barcos del jugador (que fueron
 * leidos anteriormente del archivo), todas las posiciones de barcos_jugador
 * deben ser validas.
 * Post condiciones: Crea al oponente inicializando todos los campos del mismo.
 * En caso de error, libera cualquier memoria asignada antes de retornar
 * y retorna el codigo de error correspondiente.
 */
codigo_error_t crear_juego(juego_t *juego, barco_t barcos_jugador[CANT_BARCOS]) {
  juego->jugador = jugador_crear(barcos_jugador);
  if (juego->jugador == NULL) {
    return ERR_MEMORIA;
  }
  juego->oponente = oponente_crear(barcos_jugador);
  if (juego->oponente == NULL) {
    free(juego->jugador);
    return ERR_MEMORIA;
  }
  juego->reporte = inicializar_reporte();
  if (juego->reporte == NULL) {
    free(juego->jugador);
    free(juego->oponente);
    return ERR_MEMORIA;
  }

  return NO_ERR;
}

/*
 * Pre condiciones: El vector dinámico debe estar correctamente inicializado, y la coordenada recibida debe ser válida.
 * Post condiciones: Agrega la coordenada recibida al vector dinámico de disparos realizados. Devuelve NO_ERR si se
 * registró correctamente, o un código de error específico en caso contrario. En caso de error, el vector dinámico
 * permanece sin cambios.
 */
codigo_error_t registrar_disparo(vector_dinamico_coordenada_t *vector_de_disparos, coordenada_t disparo) {
  unsigned long nueva_cantidad_elementos = (unsigned long)(vector_de_disparos->cant_elementos + 1);
  coordenada_t *nuevos_disparos_realizados =
      realloc(vector_de_disparos->elementos, nueva_cantidad_elementos * sizeof(coordenada_t));

  if (nuevos_disparos_realizados == NULL) {
    return ERR_MEMORIA;
  }

  vector_de_disparos->elementos = nuevos_disparos_realizados;

  vector_de_disparos->elementos[vector_de_disparos->cant_elementos] = disparo;
  vector_de_disparos->cant_elementos++;

  return NO_ERR;
}

/*
 * Pre condiciones: El vector dinámico debe estar correctamente inicializado, la coordenada recibida debe ser válida, y
 * el resultado debe ser un carácter válido (A, T, H).
 * Post condiciones: Agrega la coordenada y el resultado recibidos al vector dinámico de disparos realizados. Devuelve
 * NO_ERR si se registró correctamente, o un código de error específico en caso contrario. En caso de error, el vector
 * dinámico permanece sin cambios.
 */
codigo_error_t registrar_disparo_y_resultado(vector_dinamico_disparo_y_resultado_t *vector_de_disparos_y_resultado,
                                             coordenada_t disparo, char resultado) {
  unsigned long nueva_cantidad_elementos = (unsigned long)(vector_de_disparos_y_resultado->cant_elementos + 1);
  disparo_y_resultado_t *nuevos_disparos_realizados =
      realloc(vector_de_disparos_y_resultado->elementos, nueva_cantidad_elementos * sizeof(disparo_y_resultado_t));

  if (nuevos_disparos_realizados == NULL) {
    return ERR_MEMORIA;
  }

  vector_de_disparos_y_resultado->elementos = nuevos_disparos_realizados;

  vector_de_disparos_y_resultado->elementos[vector_de_disparos_y_resultado->cant_elementos].disparo = disparo;
  vector_de_disparos_y_resultado->elementos[vector_de_disparos_y_resultado->cant_elementos].resultado = resultado;
  vector_de_disparos_y_resultado->cant_elementos++;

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
  if (indice_barco_tocado == INDICE_NO_ENCONTRADO) {
    return AGUA;
  }

  if (barco_esta_hundido(jugador->barcos[indice_barco_tocado], jugador->disparos_recibidos)) {
    return HUNDIDO;
  }

  return TOCADO;
}

/*
 * Pre condiciones: La coordenada recibida debe estar declarada pero no inicializada, y el formato de la entrada debe
 * ser correcto (dos números enteros separados por un punto y coma).
 * Post condiciones: Lee una coordenada desde la entrada estándar, y la almacena en el puntero recibido. Devuelve NO_ERR
 * si se leyó correctamente, o un código de error específico en caso contrario.
 */
codigo_error_t leer_coordenada_desde_entrada(coordenada_t *coordenada_leida) {
  int elementos_obtenidos = scanf(FORMATO_SCAN_COORDENADA_ENTRADA, &coordenada_leida->fila, &coordenada_leida->columna);

  int basura_en_el_buffer;
  while ((basura_en_el_buffer = getchar()) != '\n' && basura_en_el_buffer != EOF)
    ;

  if (elementos_obtenidos != 2) {
    return ERR_FORMATO_ELEMENTOS;
  }

  coordenada_leida->fila -= OFFSET_COORD_INTERACCION_USUARIO;
  coordenada_leida->columna -= OFFSET_COORD_INTERACCION_USUARIO;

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
    printf("%s", MENSAJE_DISPARO);
    int error_lectura = leer_coordenada_desde_entrada(&coordenada_disparo);

    if (error_lectura != NO_ERR) {
      coordenada_valida = false;
      printf("%s", MENSAJE_DISPARO_ERR_FORMATO);

    } else if (!coordenada_es_valida(coordenada_disparo)) {
      coordenada_valida = false;
      printf("%s", MENSAJE_DISPARO_ERR_COORDENADAS);

    } else if (coordenada_esta_en_disparo_y_resultado(jugador->disparos_realizados, coordenada_disparo)) {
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

/*
 * Pre condiciones: -
 * Post condiciones: Elimina al reporte de la memoria junto con todos sus campos.
 */
void reporte_destruir(reporte_t *reporte) { free(reporte); }

/*
 * Pre condiciones: Juego debe estar previamente creado con `juego_crear`.
 * Post condiciones: Elimina al juego de la memoria junto con todos sus campos.
 */
void destruir_juego(juego_t *juego) {
  jugador_destruir(juego->jugador);
  oponente_destruir(juego->oponente);
  reporte_destruir(juego->reporte);
}

/*
 * Pre condiciones: -
 * Post condiciones: Imprime un mensaje de bienvenida al juego.
 */
void mostrar_bienvenida() { printf("%s", MENSAJE_BIENVENIDA); }

/*
 * Pre condiciones: Juego debe estar previamente creado con `juego_crear`.
 * Post condiciones: Muestra el tablero del jugador, indicando la posición de sus barcos, los disparos recibidos, y los
 * disparos realizados. Las posiciones de los barcos que no han sido tocados se representan con 'B', las posiciones de
 * los barcos que han sido tocados pero no hundidos se representan con 'T', las posiciones de los barcos que han sido
 * hundidos se representan con 'H', las posiciones donde el oponente ha disparado pero no hay barco se representan con
 * 'A', y las posiciones que el jugador no ha disparado se representan con '.'.
 */
void mostrar_tablero_jugador(juego_t *juego) {
  printf("%s", MENSAJE_TABLERO_TOPE_JUGADOR);

  for (int fila = COORD_MIN_INTERNAL; fila <= COORD_MAX_INTERNAL; fila++) {

    if (fila + OFFSET_COORD_INTERACCION_USUARIO < 10) {
      printf("%s", MENSAJE_TABLERO_LATERAL_JUGADOR_ESPACIO);
    }
    printf(MENSAJE_TABLERO_LATERAL_JUGADOR, fila + OFFSET_COORD_INTERACCION_USUARIO);

    for (int columna = COORD_MIN_INTERNAL; columna <= COORD_MAX_INTERNAL; columna++) {
      coordenada_t coordenada_actual = {fila, columna};

      int indice_barco = indice_de_barco_con_coordenada(coordenada_actual, juego->jugador->barcos);
      bool es_barco = indice_barco != INDICE_NO_ENCONTRADO;

      if (!es_barco) {
        printf(FORMATO_CASILLA_JUGADOR, REPRESENTACION_AGUA);

      } else if (barco_esta_hundido(juego->jugador->barcos[indice_barco], juego->jugador->disparos_recibidos)) {
        printf(FORMATO_CASILLA_JUGADOR, REPRESENTACION_HUNDIDO);

      } else if (coordenada_esta_en_vector_dinamico(juego->jugador->disparos_recibidos, coordenada_actual)) {
        printf(FORMATO_CASILLA_JUGADOR, REPRESENTACION_TOCADO);

      } else {
        printf(FORMATO_CASILLA_JUGADOR, REPRESENTACION_BARCO);
      }
    }

    printf("%s", MENSAJE_TABLERO_FIN_DE_LINEA_JUGADOR);
  }

  printf("%s", MENSAJE_TABLERO_FIN_DE_TABLERO_JUGADOR);
}

/*
 * Pre condiciones: Juego debe estar previamente creado con `juego_crear`.
 * Post condiciones: Muestra el tablero del oponente, indicando la posición de los disparos realizados por el jugador, y
 * los resultados de esos disparos. Las posiciones donde el jugador ha disparado pero no hay barco se representan con
 * 'A', las posiciones de los barcos que han sido tocados pero no hundidos se representan con 'T', las posiciones de los
 * barcos que han sido hundidos se representan con 'H', y las posiciones que el jugador no ha disparado se representan
 * con '.'.
 */
void mostrar_tablero_oponente(juego_t *juego) {
  printf("%s", MENSAJE_TABLERO_TOPE_OPONENTE);

  for (int fila = COORD_MIN_INTERNAL; fila <= COORD_MAX_INTERNAL; fila++) {

    if (fila + OFFSET_COORD_INTERACCION_USUARIO < 10) {
      printf("%s", MENSAJE_TABLERO_LATERAL_OPONENTE_ESPACIO);
    }
    printf(MENSAJE_TABLERO_LATERAL_OPONENTE, fila + OFFSET_COORD_INTERACCION_USUARIO);

    for (int columna = COORD_MIN_INTERNAL; columna <= COORD_MAX_INTERNAL; columna++) {
      coordenada_t coordenada_actual = {fila, columna};
      int indice_disparo =
          indice_de_coordenada_en_disparo_y_resultado(juego->jugador->disparos_realizados, coordenada_actual);

      if (indice_disparo == INDICE_NO_ENCONTRADO) {
        printf(FORMATO_CASILLA_OPONENTE, REPRESENTACION_DESCONOCIDO);

      } else {
        char resultado_disparo = juego->jugador->disparos_realizados.elementos[indice_disparo].resultado;

        switch (resultado_disparo) {
        case AGUA:
          printf(FORMATO_CASILLA_OPONENTE, REPRESENTACION_AGUA);
          break;

        case TOCADO:
          printf(FORMATO_CASILLA_OPONENTE, REPRESENTACION_TOCADO);
          break;

        case HUNDIDO:
          printf(FORMATO_CASILLA_OPONENTE, REPRESENTACION_HUNDIDO);
          break;
        }
      }
    }

    printf("%s", MENSAJE_TABLERO_FIN_DE_LINEA_OPONENTE);
  }

  printf("%s", MENSAJE_TABLERO_FIN_DE_TABLERO_OPONENTE);
}

/*
 * Pre condiciones: Juego debe estar previamente creado con `juego_crear`.
 * Post condiciones: Muestra el tablero del jugador, indicando la posición de sus barcos, los disparos recibidos, y los
 * disparos realizados. Las posiciones de los barcos que no han sido tocados se representan con 'B', las posiciones de
 * los barcos que han sido tocados pero no hundidos se representan con 'T', las posiciones de los barcos que han sido
 * hundidos se representan con 'H', las posiciones donde el oponente ha disparado pero no hay barco se representan con
 * 'A', y las posiciones que el jugador no ha disparado se representan con '.'.
 */
void mostrar_tablero(juego_t *juego) {
  mostrar_tablero_oponente(juego);
  mostrar_tablero_jugador(juego);
}

/*
 * Pre condiciones: Juego debe estar previamente creado con `juego_crear`.
 * Post condiciones: Realiza el turno del jugador, que consiste en pedir al jugador que ingrese las coordenadas de su
 * disparo, registrar el disparo realizado, y mostrar el resultado del disparo (Agua, Tocado, o Hundido).
 */
codigo_error_t turno_jugador(juego_t *juego) {
  coordenada_t disparo = jugador_realiza_disparo(juego->jugador);
  char resultado_disparo = oponente_recibe_disparo(juego->oponente, disparo);

  codigo_error_t error_registro =
      registrar_disparo_y_resultado(&juego->jugador->disparos_realizados, disparo, resultado_disparo);
  if (error_registro != NO_ERR) {
    return error_registro;
  }

  switch (resultado_disparo) {
  case AGUA:
    juego->reporte->balas_aliadas_erradas++;
    break;

  case HUNDIDO:
    juego->reporte->barcos_enemigos_hundidos++;
    // fallthrough

  case TOCADO:
    juego->reporte->balas_aliadas_acertadas++;
    break;
  }

  printf(MENSAJE_RESULTADO_DISPARO_JUGADOR, disparo.fila + OFFSET_COORD_INTERACCION_USUARIO,
         disparo.columna + OFFSET_COORD_INTERACCION_USUARIO, resultado_disparo);

  return NO_ERR;
}

/*
 * Pre condiciones: Juego debe estar previamente creado con `juego_crear`.
 * Post condiciones: Realiza el turno del oponente, que consiste en que el oponente elige una coordenada para disparar,
 * se registra el disparo recibido por el jugador, y se muestra el resultado del disparo (Agua, Tocado, o Hundido).
 */
codigo_error_t turno_oponente(juego_t *juego) {
  coordenada_t disparo = oponente_realiza_disparo(juego->oponente);
  int indice_barco_tocado = indice_de_barco_con_coordenada(disparo, juego->jugador->barcos);
  if (indice_barco_tocado != INDICE_NO_ENCONTRADO) {
    codigo_error_t error_registro = registrar_disparo(&juego->jugador->disparos_recibidos, disparo);
    if (error_registro != NO_ERR) {
      return error_registro;
    }
  }
  char resultado_disparo = jugador_recibe_disparo(juego->jugador, indice_barco_tocado);

  switch (resultado_disparo) {
  case AGUA:
    juego->reporte->balas_enemigas_erradas++;
    break;

  case HUNDIDO:
    juego->reporte->barcos_aliados_sobrevivientes--;
    // fallthrough

  case TOCADO:
    juego->reporte->balas_enemigas_acertadas++;
    break;
  }

  printf(MENSAJE_RESULTADO_DISPARO_OPONENTE, disparo.fila + OFFSET_COORD_INTERACCION_USUARIO,
         disparo.columna + OFFSET_COORD_INTERACCION_USUARIO, resultado_disparo);

  return NO_ERR;
}

/*
 * Pre condiciones: Juego debe estar previamente creado con `juego_crear`.
 * Post condiciones: Devuelve el estado actual del juego, que puede ser JUEGO_EN_CURSO, GANO_EL_JUGADOR, u
 * GANO_EL_OPONENTE.
 */
int estado_actual_del_juego(juego_t *juego) {
  if (juego->reporte->barcos_enemigos_hundidos >= CANT_BARCOS) {
    return GANO_EL_JUGADOR;
  } else if (juego->reporte->barcos_aliados_sobrevivientes <= 0) {
    return GANO_EL_OPONENTE;
  }

  return JUEGO_EN_CURSO;
}

/*
 * Pre condiciones: Juego debe estar previamente creado con `juego_crear`.
 * Post condiciones: Inicia el juego mostrando un mensaje de bienvenida, y alterna los turnos entre el jugador y el
 * oponente hasta que el juego termine (cuando uno de los jugadores haya hundido todos los barcos del otro).
 */
codigo_error_t iniciar_juego(juego_t *juego) {
  int turno_actual = PRIMER_TURNO;
  codigo_error_t ultimo_error = NO_ERR;

  mostrar_bienvenida();
  mostrar_tablero(juego);
  while (ultimo_error == NO_ERR && estado_actual_del_juego(juego) == JUEGO_EN_CURSO) {
    switch (turno_actual) {
    case TURNO_JUGADOR:
      ultimo_error = turno_jugador(juego);
      turno_actual = TURNO_OPONENTE;
      break;

    case TURNO_OPONENTE:
      ultimo_error = turno_oponente(juego);
      turno_actual = TURNO_JUGADOR;
      break;
    }

    if (ultimo_error == NO_ERR && turno_actual == PRIMER_TURNO) {
      mostrar_tablero(juego);
    }
  }

  if (ultimo_error != NO_ERR) {
    return ultimo_error;
  }

  return NO_ERR;
}

/*
 * Pre condiciones: Juego debe estar previamente creado con `juego_crear`.
 * Post condiciones: Muestra el reporte final del juego, indicando la cantidad de balas aliadas acertadas, balas aliadas
 * erradas, balas enemigas acertadas, balas enemigas erradas, barcos enemigos hundidos, y barcos aliados sobrevivientes.
 */
void mostrar_reporte_final(juego_t *juego) {
  printf(FORMATO_PRINT_REPORTE, juego->reporte->balas_aliadas_acertadas, juego->reporte->balas_aliadas_erradas,
         juego->reporte->balas_enemigas_acertadas, juego->reporte->balas_enemigas_erradas,
         juego->reporte->barcos_enemigos_hundidos, juego->reporte->barcos_aliados_sobrevivientes);
}

/*
 * Pre condiciones: Juego debe estar previamente creado con `juego_crear`, y el juego debe haber terminado (cuando uno
 * de los jugadores haya hundido todos los barcos del otro).
 * Post condiciones: Muestra un mensaje indicando el resultado final del juego, que puede ser "¡Felicitaciones, has
 * ganado!" si el jugador ganó, o "Lo siento, has perdido. ¡Mejor suerte la próxima vez!" si el oponente ganó.
 */
void mostrar_mensaje_final(juego_t *juego) {
  int estado_final = estado_actual_del_juego(juego);

  switch (estado_final) {
  case GANO_EL_JUGADOR:
    printf("%s", MENSAJE_FIN_JUEGO_GANADOR_JUGADOR);
    break;

  case GANO_EL_OPONENTE:
    printf("%s", MENSAJE_FIN_JUEGO_GANADOR_OPONENTE);
    break;
  }
}

/*
 * Pre condiciones: Juego debe estar previamente creado con `juego_crear`, y la ruta del archivo de reporte debe ser
 * válida para escritura.
 * Post condiciones: Crea un archivo de reporte con el formato especificado, escribiendo la información del reporte del
 * juego. Devuelve NO_ERR si se creó correctamente, o un código de error específico en caso contrario.
 */
codigo_error_t crear_reporte(juego_t *juego, const char *ruta_archivo_reporte) {
  FILE *archivo_reporte = fopen(ruta_archivo_reporte, "w+");
  if (archivo_reporte == NULL) {
    return ERR_ARCHIVO_REPORTE;
  }

  fprintf(archivo_reporte, FORMATO_PRINT_REPORTE, juego->reporte->balas_aliadas_acertadas,
          juego->reporte->balas_aliadas_erradas, juego->reporte->balas_enemigas_acertadas,
          juego->reporte->balas_enemigas_erradas, juego->reporte->barcos_enemigos_hundidos,
          juego->reporte->barcos_aliados_sobrevivientes);

  fclose(archivo_reporte);

  return NO_ERR;
}

int main(int argc, char *argv[]) {
  if (argc != CANT_ARGUMENTOS) {
    return tirar_error(ERR_ARGS);
  }

  const char *RUTA_ARCHIVO_BARCOS = argv[INDICE_DE_ARG_ARCHIVO_BARCOS];
  const char *RUTA_ARCHIVO_REPORTE = argv[INDICE_DE_ARG_ARCHIVO_REPORTE];

  barco_t barcos_jugador[CANT_BARCOS];

  codigo_error_t error_carga_de_barcos = cargar_archivo_barcos(RUTA_ARCHIVO_BARCOS, barcos_jugador);

  if (error_carga_de_barcos != NO_ERR) {
    return tirar_error(error_carga_de_barcos);
  }

  juego_t juego;

  codigo_error_t error_crear_juego = crear_juego(&juego, barcos_jugador);
  if (error_crear_juego != NO_ERR) {
    return tirar_error(error_crear_juego);
  }

  for (int indice_barco_jugador_original = 0; indice_barco_jugador_original < CANT_BARCOS;
       indice_barco_jugador_original++) {
    free(barcos_jugador[indice_barco_jugador_original].posiciones);
  }

  codigo_error_t error_iniciar_juego = iniciar_juego(&juego);
  if (error_iniciar_juego != NO_ERR) {
    destruir_juego(&juego);
    return tirar_error(error_iniciar_juego);
  }

  mostrar_reporte_final(&juego);
  mostrar_mensaje_final(&juego);

  codigo_error_t error_creacion_reporte = crear_reporte(&juego, RUTA_ARCHIVO_REPORTE);
  if (error_creacion_reporte != NO_ERR) {
    destruir_juego(&juego);
    return tirar_error(error_creacion_reporte);
  }

  destruir_juego(&juego);

  return NO_ERR;
}
