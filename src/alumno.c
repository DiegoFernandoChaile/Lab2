/**
 * @file alumno.c
 * @brief Implementacion privada de funciones para el manejo de alumnos
 */

#include "alumno.h"
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

/**
 * @brief Estructura que representa un alumno
 * @param nombre Nombre del alumno
 * @param apellido Apellido del alumno
 * @param documento Documento del alumno
 * @param ocupado Indica si el alumno está ocupado
 */

struct alumno_s {
    char nombre[MAX_NOMBRE];
    char apellido[MAX_APELLIDO];
    int documento;
    int ocupado;
};

#ifndef DINAMICO
static struct alumno_s instancias[MAX_INSTANCIAS];
#endif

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


/**
 * @brief Crea un alumno asignando memoria de forma estatica o dinámica según la configuración.
 * @param apellido Apellido del alumno
 * @param nombre Nombre del alumno
 * @param documento Documento del alumno
 * @return alumno_t Puntero al alumno creado o NULL si falló.
 */

alumno_t AlumnoCrear(const char * apellido, const char * nombre, int documento) {
    alumno_t self = NULL;
#ifdef DINAMICO
    self = malloc(sizeof(struct alumno_s));
#else
    for (int i = 0; i < MAX_INSTANCIAS; i++) {
        if (!instancias[i].ocupado) {
            self = &instancias[i];
            self->ocupado = 1;
            break;
        }
    }
#endif

    if (self) {
        strncpy(self->nombre, nombre, sizeof(self->nombre) - 1);
        strncpy(self->apellido, apellido, sizeof(self->apellido) - 1);
        self->documento = documento;
    }
    return self;
}


int AlumnoSerializar(alumno_t alumno, char *resultado, size_t max) {
    int total = 0;

    /**
     * @brief 1. Abrir JSON
    */

    if (ComprobarYSumar(snprintf(resultado + total, max - total, "{"), max - total, &total) == -1) return -1;

    /**
     * @brief 2. Nombre
     */
    if (ComprobarYSumar(serializarTexto(resultado + total, max - total, "nombre", alumno->nombre), max - total, &total) == -1) return -1;

    /**
     * @brief 3. Coma
     */
    if (ComprobarYSumar(snprintf(resultado + total, max - total, ","), max - total, &total) == -1) return -1;

    /**
     * @brief 4. Apellido
     */
    if (ComprobarYSumar(serializarTexto(resultado + total, max - total, "apellido", alumno->apellido), max - total, &total) == -1) return -1;

    /**
     * @brief 5. Coma
     */
    if (ComprobarYSumar(snprintf(resultado + total, max - total, ","), max - total, &total) == -1) return -1;

    /**
     * @brief 6. Documento
     */
    if (ComprobarYSumar(serializarNumero(resultado + total, max - total, "documento", alumno->documento), max - total, &total) == -1) return -1;

    /**
     * @brief 7. Cerrar JSON
     */
    if (ComprobarYSumar(snprintf(resultado + total, max - total, "}"), max - total, &total) == -1) return -1;

    return total;
}