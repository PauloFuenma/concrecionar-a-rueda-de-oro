#include <stdio.h>
#include <string.h>
#include "operaciones.h"
#include "restricciones.h"

void menu() {
    puts("\n===== CONCESIONARIA RUEDAS DE ORO =====");
    puts("1. Agregar vehiculos");
    puts("2. Mostrar inventario");
    puts("3. Buscar vehiculos");
    puts("4. Registrar venta");
    puts("0. Salir");
}

void agregarVehiculos() {
    FILE *f = fopen(ARCHIVO_VEHICULOS, "ab");
    if(!f) return;

    int n = leerEntero("Cuantos vehiculos desea ingresar:");

    for(int i = 0; i < n; i++) {
        Vehiculo v;

        do {
            v.id = leerEntero("ID:");
        } while(idExiste(v.id));

        do {
            leerTexto("Marca:", v.marca, 30);
        } while(!soloLetras(v.marca));
        pasarMinusculas(v.marca);

        leerTexto("Modelo:", v.modelo, 30);

        leerTexto("Tipo:", v.tipo, 30);
        pasarMinusculas(v.tipo);

        do {
            v.anio = leerEntero("Anio (1900-2100):");
        } while(v.anio < 1900 || v.anio > 2100);

        do {
            v.precio = leerFloat("Precio:");
        } while(v.precio <= 0);

        do {
            leerTexto("Condicion (nuevo/usado):", v.condicion, 10);
            pasarMinusculas(v.condicion);
        } while(strcmp(v.condicion, "nuevo") && strcmp(v.condicion, "usado"));

        v.disponible = 1;
        fwrite(&v, sizeof(Vehiculo), 1, f);
    }

    fclose(f);
    puts(" Vehiculos guardados.");
}

void mostrarVehiculos() {
    FILE *f = fopen(ARCHIVO_VEHICULOS, "rb");
    if(!f) return;

    Vehiculo v;
    while(fread(&v, sizeof(Vehiculo), 1, f)) {
        printf("\nID:%d | %s | %s | %.2f | %s\n",
               v.id, v.marca, v.modelo, v.precio,
               v.disponible ? "Disponible" : "Vendido");
    }
    fclose(f);
}

void buscarVehiculos() {
    FILE *f = fopen(ARCHIVO_VEHICULOS, "rb");
    if(!f) return;

    char marca[30], tipo[30], condicion[10];
    float precioMax;

    leerTexto("Marca:", marca, 30);
    pasarMinusculas(marca);

    leerTexto("Tipo:", tipo, 30);
    pasarMinusculas(tipo);

    leerTexto("Condicion:", condicion, 10);
    pasarMinusculas(condicion);

    precioMax = leerFloat("Precio maximo:");

    Vehiculo v;
    int encontrados = 0;

    while(fread(&v, sizeof(Vehiculo), 1, f)) {
        if(v.disponible &&
           strcmp(v.marca, marca) == 0 &&
           strcmp(v.tipo, tipo) == 0 &&
           strcmp(v.condicion, condicion) == 0 &&
           v.precio <= precioMax) {

            printf(" %d | %s | %.2f\n", v.id, v.modelo, v.precio);
            encontrados++;
        }
    }

    if(!encontrados)
        puts(" No hay coincidencias.");

    fclose(f);
}

void registrarVenta() {
    FILE *f = fopen(ARCHIVO_VEHICULOS, "rb+");
    FILE *fv = fopen(ARCHIVO_VENTAS, "ab");
    if(!f || !fv) return;

    int id = leerEntero("ID a vender:");
    Vehiculo v;
    long pos;
    int ok = 0;

    while(fread(&v, sizeof(Vehiculo), 1, f)) {
        if(v.id == id && v.disponible) {
            pos = ftell(f) - sizeof(Vehiculo);
            ok = 1;
            break;
        }
    }

    if(!ok) {
        puts(" Vehiculo no disponible.");
        fclose(f); fclose(fv);
        return;
    }

    Venta venta;
    leerTexto("Cliente:", venta.cliente, 50);
    venta.idVehiculo = v.id;
    venta.precioVenta = v.precio;

    v.disponible = 0;
    fseek(f, pos, SEEK_SET);
    fwrite(&v, sizeof(Vehiculo), 1, f);
    fwrite(&venta, sizeof(Venta), 1, fv);

    puts(" Venta registrada.");

    fclose(f);
    fclose(fv);
}
