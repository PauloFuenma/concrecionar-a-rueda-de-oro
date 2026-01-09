#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include "restricciones.h"
#include "operaciones.h"

void pasarMinusculas(char *texto) {
    for(char *p = texto; *p; p++)
        *p = tolower(*p);
}

int soloLetras(char *texto) {
    for(char *p = texto; *p; p++) {
        if(!isalpha(*p) && *p != ' ')
            return 0;
    }
    return 1;
}

void leerTexto(char *mensaje, char *buffer, int tam) {
    do {
        puts(mensaje);
        fgets(buffer, tam, stdin);
        buffer[strcspn(buffer, "\n")] = '\0';
    } while(strlen(buffer) == 0);
}

int leerEntero(char *mensaje) {
    char buffer[50];
    int valor;
    while(1) {
        puts(mensaje);
        fgets(buffer, 50, stdin);
        if(sscanf(buffer, "%d", &valor) == 1)
            return valor;
        puts("Solo numeros enteros.");
    }
}

float leerFloat(char *mensaje) {
    char buffer[50];
    float valor;
    while(1) {
        puts(mensaje);
        fgets(buffer, 50, stdin);
        if(sscanf(buffer, "%f", &valor) == 1)
            return valor;
        puts(" Solo numeros.");
    }
}

int idExiste(int id) {
    FILE *f = fopen("vehiculos.dat", "rb");
    if(!f) return 0;

    Vehiculo v;
    while(fread(&v, sizeof(Vehiculo), 1, f)) {
        if(v.id == id) {
            fclose(f);
            return 1;
        }
    }
    fclose(f);
    return 0;
}
