/**
 * @file alumno.h
 * @brief Definición pública de la interfaz para el manejo de alumnos
 */

#ifndef ALUMNO_H
#define ALUMNO_H

#include <stddef.h>

/**
 * @brief Tamaño máximo para el nombre/apellido del alumno.
 */

#define MAX_NOMBRE 40
#define MAX_APELLIDO 40

/**
 * @brief Número máximo de instancias de alumno.
 */
#define MAX_INSTANCIAS 10

/**
 * @brief Tamaño del buffer para almacenar el JSON generado.
 */
#define TAM_BUFFER 200

/**
 * @brief Puntero a la estructura que representa un alumno.
 */
typedef struct alumno_s * alumno_t;

/**
 * @brief Crea una instancia de un alumno.
 * @param apellido Apellido del alumno.
 * @param nombre Nombre del alumno.
 * @param documento DNI del alumno.
 * @return alumno_t Puntero al alumno creado o NULL si falló.
 */
alumno_t AlumnoCrear(const char *nombre, const char *apellido, int documento);

/**
 * @brief Serializa los datos del alumno a formato JSON.
 * @param alumno Puntero al alumno.
 * @param resultado Buffer donde se escribirá el JSON.
 * @param max Tamaño máximo del buffer.
 * @return int Longitud generada o -1 si hubo error de espacio.
 */
int AlumnoSerializar(alumno_t alumno, char * resultado, size_t max);

#endif