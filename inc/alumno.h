#ifndef ALUMNO_H
#define ALUMNO_H

#include <stddef.h>

/**
 * @brief Estructura que representa un alumno
 */
typedef struct alumno_s {
    char nombre[40];
    char apellido[40];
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