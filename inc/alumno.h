#ifndef ALUMNO_H
#define ALUMNO_H

#include <stddef.h>

/**
 * @brief Tamaño máximo para el nombre/apellido del alumno
 */

#define MAX_NOMBRE 40
#define MAX_APELLIDO 40

/**
 * @brief Tamaño del buffer para almacenar el JSON generado.
 */
#define TAM_BUFFER 200

/**
 * @brief Estructura que representa un alumno
 */
typedef struct alumno_s {
    char nombre[MAX_NOMBRE];
    char apellido[MAX_APELLIDO];
    int documento;
} alumno_t;

/**
 * @brief Serializa un alumno a formato JSON
 * 
 * @param alumno puntero al alumno
 * @param resultado buffer de salida
 * @param max tamaño del buffer
 * @return longitud generada o -1 si no hay espacio suficiente
 */
int Serializar(const alumno_t *alumno, char *resultado, size_t max);

#endif