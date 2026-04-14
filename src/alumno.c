#include "alumno.h"
#include <stdio.h>

// funciones internas
static int serializarTexto(char *dest, size_t max, const char *clave, const char *valor) {
    return snprintf(dest, max, "\"%s\":\"%s\"", clave, valor);
}

static int serializarNumero(char *dest, size_t max, const char *clave, int valor) {
    return snprintf(dest, max, "\"%s\":%d", clave, valor);
}

int Serializar(const alumno_t *alumno, char *resultado, size_t max) {
    int total = 0;

    int n = snprintf(resultado, max, "{");
    if (n < 0 || n >= max) return -1;
    total += n;

    n = serializarTexto(resultado + total, max - total, "nombre", alumno->nombre);
    if (n < 0 || n >= (int)(max - total)) return -1;
    total += n;

    n = snprintf(resultado + total, max - total, ",");
    total += n;

    n = serializarTexto(resultado + total, max - total, "apellido", alumno->apellido);
    if (n < 0 || n >= (int)(max - total)) return -1;
    total += n;

    n = snprintf(resultado + total, max - total, ",");
    total += n;

    n = serializarNumero(resultado + total, max - total, "documento", alumno->documento);
    if (n < 0 || n >= (int)(max - total)) return -1;
    total += n;

    n = snprintf(resultado + total, max - total, "}");
    total += n;

    return total;
}