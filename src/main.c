/**
 * @file main.c
 * @brief Programa de prueba para serializar un alumno
 */


#include <stdio.h>
#include "alumno.h"

/**
 * @brief Función principal del programa.
 */

int main(void) {
    alumno_t alumno = AlumnoCrear("Chaile", "DiegoFernando", 43751545);

    if (alumno == NULL) {
        printf("Error: No hay espacio para crear el alumno.\n");
        return 1;
    }

    char buffer[TAM_BUFFER];

/**
 * @brief Serializa el alumno a formato JSON y lo imprime.
 */

    int len = AlumnoSerializar(alumno, buffer, sizeof(buffer));

    if (len < 0) {
        printf("Error: buffer insuficiente.\n");
        return 1;
    }

    printf("JSON Generado:\n%s\n", buffer);

    return 0;
}