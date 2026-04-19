/**
 * @file alumno.c
 * @brief Implementacion de funciones para el manejo de alumnos
 */

#include "alumno.h"
#include <stdio.h>

/**
 * @brief Comprueba si hubo error en snprintf y actualiza el total.
 */
static int ComprobarYSumar(int n, size_t disponible, int *total) {
    if (n < 0 || n >= (int)disponible) {
        return -1;
    }
    *total += n;
    return 0;
}

// funciones internas
/**
 * @brief Serializa un campo de texto en formato JSON
 */

static int serializarTexto(char *dest, size_t max, const char *clave, const char *valor) {
    return snprintf(dest, max, "\"%s\":\"%s\"", clave, valor);
}

/**
 * @brief Serializa un campo numérico en formato JSON
 */
static int serializarNumero(char *dest, size_t max, const char *clave, int valor) {
    return snprintf(dest, max, "\"%s\":%d", clave, valor);
}

int Serializar(const alumno_t *alumno, char *resultado, size_t max) {
    int total = 0;

    // 1. Abrir JSON
    if (ComprobarYSumar(snprintf(resultado + total, max - total, "{"), max - total, &total) == -1) return -1;

    // 2. Nombre
    if (ComprobarYSumar(serializarTexto(resultado + total, max - total, "nombre", alumno->nombre), max - total, &total) == -1) return -1;

    // 3. Coma
    if (ComprobarYSumar(snprintf(resultado + total, max - total, ","), max - total, &total) == -1) return -1;

    // 4. Apellido
    if (ComprobarYSumar(serializarTexto(resultado + total, max - total, "apellido", alumno->apellido), max - total, &total) == -1) return -1;

    // 5. Coma
    if (ComprobarYSumar(snprintf(resultado + total, max - total, ","), max - total, &total) == -1) return -1;

    // 6. Documento
    if (ComprobarYSumar(serializarNumero(resultado + total, max - total, "documento", alumno->documento), max - total, &total) == -1) return -1;

    // 7. Cerrar JSON
    if (ComprobarYSumar(snprintf(resultado + total, max - total, "}"), max - total, &total) == -1) return -1;

    return total;
}