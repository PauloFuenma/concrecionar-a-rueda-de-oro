#ifndef OPERACIONES_H
#define OPERACIONES_H

#define ARCHIVO_VEHICULOS "vehiculos.dat"
#define ARCHIVO_VENTAS "ventas.dat"

typedef struct {
    int id;
    char marca[30];
    char modelo[30];
    char tipo[30];
    int anio;
    float precio;
    char condicion[10];
    int disponible;
} Vehiculo;

typedef struct {
    int idVehiculo;
    char cliente[50];
    float precioVenta;
} Venta;

void menu();
void agregarVehiculos();
void mostrarVehiculos();
void buscarVehiculos();
void registrarVenta();

#endif
