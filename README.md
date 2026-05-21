# Venciendo a los Magios — Batalla Naval

Descripción

Proyecto del Trabajo Práctico Nº2 de Fundamentos de Programación (cátedra Méndez). Implementa una versión de Batalla Naval en C donde el jugador disputa contra un oponente provisto por un TDA externo.

Compilación

gcc *.c oponente.o -o batalla_naval -std=c99 -Wall -Wconversion -Werror -lm

Uso

./batalla_naval <archivo_barcos> <archivo_reporte>

- archivo_barcos: CSV con líneas <fila>;<columna>;<direccion>;<largo>. Debe contener la flota: un barco de largo 5, uno de largo 4, dos de largo 3 y uno de largo 2. Direcciones: N, S, E u O. Filas/columnas indexadas desde 1.
- archivo_reporte: nombre del archivo de salida; si existe será sobrescrito.

Interfaz

El jugador ingresa disparos en formato FILA;COLUMNA (por ejemplo: 3;2). En cada turno se muestran ambos tableros (enemigo conocido y propio) y el resultado del disparo: Agua (A), Tocado (T) o Hundido (H).

TDA Oponente

Se debe usar el TDA externo con API:
- oponente_crear(barco_t barcos[CANT_BARCOS])
- char oponente_recibe_disparo(oponente_t*, coordenada_t)
- coordenada_t oponente_realiza_disparo(oponente_t*)
- oponente_destruir(oponente_t*)

Reporte final

El archivo de reporte debe contener métricas como:
Balas aliadas acertadas: X
Balas aliadas erradas: Y
Balas enemigas acertadas: Z
Balas enemigas erradas: W
Barcos enemigos hundidos: N
Barcos aliados sobrevivientes: M

Requisitos

- Manejo correcto de archivos y memoria dinámica (sin pérdidas).
- Validación de entrada y errores en caso de archivos inválidos o formatos erróneos.

Entrega

Subir a la plataforma AlgoTrón un ZIP con los archivos solicitados (sin carpetas internas).
