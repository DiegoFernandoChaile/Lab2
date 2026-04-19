/**
 * @file main.c
 * @brief Programa de prueba para serializar un alumno
 */


#include <stdio.h>
#include "alumno.h"

int main(void) {
    alumno_t alumno = {"DiegoFernando", "Chaile", 43751545};

    char buffer[TAM_BUFFER];

    int len = Serializar(&alumno, buffer, sizeof(buffer));

    if (len < 0) {
        printf("Error: buffer insuficiente\n");
        return 1;
    }

    printf("%s\n", buffer);

    return 0;
}