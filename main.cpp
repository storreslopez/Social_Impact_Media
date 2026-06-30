#include "modulos/consola.hpp"
#include <iostream>
#include "modulos/modelos.hpp"
#include "modulos/validaciones.hpp"
#include "modulos/registro.hpp"
#include "modulos/consultas.hpp"
#include "modulos/reportes.hpp"
#include "modulos/estadisticas.hpp"
#include "modulos/bienvenida.hpp"

using namespace std;

int main() {
    configurarConsolaEspanol();
    mostrarBienvenida();

    int opcion;

    do {
        cout << "=========================================================\n";
        cout << "                 SOCIAL IMPACT MEDIA S.A.\n";
        cout << "          CONTROL DE CAMPAÑAS EN REDES SOCIALES\n";
        cout << "=========================================================\n";
        cout << "1. Registro de publicaciones\n";
        cout << "2. Consultas (Submenú)\n";
        cout << "3. Reportes\n";
        cout << "4. Estadísticas\n";
        cout << "5. Salir\n";
        cout << "=========================================================\n";

        opcion = leerEnteroRango("Seleccione una opcion: ", 1, 5);

        switch (opcion) {
            case 1:
                registrarPublicaciones(ARCHIVO_PUBLICACIONES, ARCHIVO_METRICAS);
                break;
            case 2:
                menuConsultas(ARCHIVO_PUBLICACIONES, ARCHIVO_METRICAS);
                break;
            case 3:
                generarReporte(ARCHIVO_PUBLICACIONES, ARCHIVO_METRICAS);
                break;
            case 4:
                mostrarEstadisticas(ARCHIVO_PUBLICACIONES, ARCHIVO_METRICAS);
                break;
            case 5:
                cout << "Saliendo del programa.\n";
                break;
        }
    } while (opcion != 5);

    return 0;
}
