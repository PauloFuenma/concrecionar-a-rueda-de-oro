#include "operaciones.h"
#include "restricciones.h"

int main() {
    int opcion;

    do {
        menu();
        opcion = leerEntero("Seleccione una opcion:");

        switch(opcion) {
            case 1: agregarVehiculos(); break;
            case 2: mostrarVehiculos(); break;
            case 3: buscarVehiculos(); break;
            case 4: registrarVenta(); break;
        }

    } while(opcion != 0);

    return 0;
}
