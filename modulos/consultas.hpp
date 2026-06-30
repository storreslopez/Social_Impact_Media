#ifndef CONSULTAS_HPP
#define CONSULTAS_HPP

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cctype>
#include "modelos.hpp"
#include "validaciones.hpp"
#include "archivos.hpp"

using namespace std;

inline MetricaPublicacion obtenerMetrica(const char archivoMetricas[], int codigo) {
    MetricaPublicacion metrica;
    metrica.codigoPublicacion = codigo;
    metrica.puntajeImpacto = 0.0;
    metrica.cpc = 0.0;
    metrica.cpi = 0.0;
    metrica.rentabilidadDigital = 0.0;
    buscarMetricaPorCodigo(archivoMetricas, codigo, metrica);
    return metrica;
}

inline void imprimirEncabezadoConsulta(bool incluirCodigo) {
    cout << fixed << setprecision(2);
    if (incluirCodigo) {
        cout << left << setw(8) << "Codigo";
    }
    cout << left
         << setw(12) << "Red"
         << setw(24) << "Community Manager"
         << setw(11) << "Tipo"
         << right
         << setw(14) << "Interacciones"
         << setw(8) << "Clics"
         << setw(12) << "Inversion"
         << setw(12) << "Puntaje"
         << setw(10) << "CPC"
         << setw(10) << "CPI"
         << setw(10) << "RD" << '\n';
}

inline void imprimirFilaConsulta(Publicacion &publicacion, MetricaPublicacion &metrica, bool incluirCodigo) {
    if (incluirCodigo) {
        cout << left << setw(8) << publicacion.codigoPublicacion;
    }
    cout << left
         << setw(12) << nombreRedSocial(publicacion.redSocial)
         << setw(24) << publicacion.communityManager
         << setw(11) << nombreTipoContenido(publicacion.tipoContenido)
         << right
         << setw(14) << publicacion.interacciones
         << setw(8) << publicacion.clics
         << setw(12) << publicacion.inversion
         << setw(12) << metrica.puntajeImpacto
         << setw(10) << metrica.cpc
         << setw(10) << metrica.cpi
         << setw(10) << metrica.rentabilidadDigital << '\n';
}

inline void consultaPorCodigo(const char archivoPublicaciones[], const char archivoMetricas[]) {
    int codigo = leerEnteroMinimo("Codigo de publicacion a consultar: ", 1);
    Publicacion publicacion;

    if (!buscarPublicacionPorCodigo(archivoPublicaciones, codigo, publicacion)) {
        cout << "No existe una publicacion con ese codigo.\n";
        return;
    }

    MetricaPublicacion metrica = obtenerMetrica(archivoMetricas, codigo);
    imprimirEncabezadoConsulta(false);
    imprimirFilaConsulta(publicacion, metrica, false);
}

inline void consultaPorRedSocial(const char archivoPublicaciones[], const char archivoMetricas[]) {
    int redSocial = leerEnteroRango("Red social (1=Facebook, 2=Instagram, 3=TikTok): ", 1, 3);
    ifstream archivo(archivoPublicaciones, ios::in | ios::binary);

    if (!archivo) {
        cout << "No hay publicaciones registradas.\n";
        return;
    }

    int totalPublicaciones = 0;
    int totalInteracciones = 0;
    double impactoTotal = 0.0;
    Publicacion publicacion;

    imprimirEncabezadoConsulta(false);
    while (archivo.read(reinterpret_cast<char*>(&publicacion), sizeof(publicacion))) {
        if (publicacion.redSocial == redSocial) {
            MetricaPublicacion metrica = obtenerMetrica(archivoMetricas, publicacion.codigoPublicacion);
            imprimirFilaConsulta(publicacion, metrica, false);
            totalPublicaciones++;
            totalInteracciones += publicacion.interacciones;
            impactoTotal += metrica.puntajeImpacto;
        }
    }
    archivo.close();

    cout << "\nTotal de publicaciones de " << nombreRedSocial(redSocial) << ": " << totalPublicaciones << '\n';
    cout << "Total de interacciones: " << totalInteracciones << '\n';
    cout << fixed << setprecision(2) << "Impacto Total: " << impactoTotal << '\n';
}

inline void consultaPorTipoContenido(const char archivoPublicaciones[], const char archivoMetricas[]) {
    int tipoContenido = leerEnteroRango("Tipo de contenido (1=Imagen, 2=Video, 3=Historia): ", 1, 3);
    ifstream archivo(archivoPublicaciones, ios::in | ios::binary);

    if (!archivo) {
        cout << "No hay publicaciones registradas.\n";
        return;
    }

    int cantidadPorRed[4] = {0, 0, 0, 0};
    double impactoTotal = 0.0;
    Publicacion publicacion;

    imprimirEncabezadoConsulta(false);
    while (archivo.read(reinterpret_cast<char*>(&publicacion), sizeof(publicacion))) {
        if (publicacion.tipoContenido == tipoContenido) {
            MetricaPublicacion metrica = obtenerMetrica(archivoMetricas, publicacion.codigoPublicacion);
            imprimirFilaConsulta(publicacion, metrica, false);
            cantidadPorRed[publicacion.redSocial]++;
            impactoTotal += metrica.puntajeImpacto;
        }
    }
    archivo.close();

    cout << "\nCantidad de publicaciones por red social:\n";
    cout << "Facebook: " << cantidadPorRed[RED_FACEBOOK] << '\n';
    cout << "Instagram: " << cantidadPorRed[RED_INSTAGRAM] << '\n';
    cout << "TikTok: " << cantidadPorRed[RED_TIKTOK] << '\n';
    cout << fixed << setprecision(2) << "Impacto Total de " << nombreTipoContenido(tipoContenido) << ": " << impactoTotal << '\n';
}

inline void consultaPorCommunityManager(const char archivoPublicaciones[], const char archivoMetricas[]) {
    char nombreBuscado[TAM_NOMBRE];
    leerNombre(nombreBuscado, TAM_NOMBRE, "Community Manager a consultar: ");

    ifstream archivo(archivoPublicaciones, ios::in | ios::binary);
    if (!archivo) {
        cout << "No hay publicaciones registradas.\n";
        return;
    }

    int encontradas = 0;
    Publicacion publicacion;

    imprimirEncabezadoConsulta(false);
    while (archivo.read(reinterpret_cast<char*>(&publicacion), sizeof(publicacion))) {
        if (cadenasIgualesIgnorandoMayusculas(publicacion.communityManager, nombreBuscado)) {
            MetricaPublicacion metrica = obtenerMetrica(archivoMetricas, publicacion.codigoPublicacion);
            imprimirFilaConsulta(publicacion, metrica, false);
            encontradas++;
        }
    }
    archivo.close();

    if (encontradas == 0) {
        cout << "No se encontraron publicaciones para ese Community Manager.\n";
    }
}

inline void consultaPorRangoInteracciones(const char archivoPublicaciones[], const char archivoMetricas[]) {
    int minimo = leerEnteroRango("Interacciones minimas: ", 0, MAX_INTERACCIONES);
    int maximo = leerEnteroRango("Interacciones maximas: ", 0, MAX_INTERACCIONES);

    if (minimo > maximo) {
        int temporal = minimo;
        minimo = maximo;
        maximo = temporal;
    }

    ifstream archivo(archivoPublicaciones, ios::in | ios::binary);
    if (!archivo) {
        cout << "No hay publicaciones registradas.\n";
        return;
    }

    int encontradas = 0;
    Publicacion publicacion;

    imprimirEncabezadoConsulta(true);
    while (archivo.read(reinterpret_cast<char*>(&publicacion), sizeof(publicacion))) {
        if (publicacion.interacciones >= minimo && publicacion.interacciones <= maximo) {
            MetricaPublicacion metrica = obtenerMetrica(archivoMetricas, publicacion.codigoPublicacion);
            imprimirFilaConsulta(publicacion, metrica, true);
            encontradas++;
        }
    }
    archivo.close();

    if (encontradas == 0) {
        cout << "No se encontraron publicaciones en ese rango.\n";
    }
}

inline char leerOpcionConsulta() {
    char opcion;
    cout << "\n================ CONSULTAS ================\n";
    cout << "A. Por codigo de publicacion\n";
    cout << "B. Por red social\n";
    cout << "C. Por tipo de contenido\n";
    cout << "D. Por Community Manager\n";
    cout << "E. Por rango de interacciones\n";
    cout << "F. Regresar al menu principal\n";
    cout << "===========================================\n";
    cout << "Seleccione una opcion: ";
    cin >> opcion;
    limpiarBufferEntrada();
    return static_cast<char>(toupper(static_cast<unsigned char>(opcion)));
}

inline void menuConsultas(const char archivoPublicaciones[], const char archivoMetricas[]) {
    char opcion;

    do {
        opcion = leerOpcionConsulta();

        switch (opcion) {
            case 'A':
                consultaPorCodigo(archivoPublicaciones, archivoMetricas);
                break;
            case 'B':
                consultaPorRedSocial(archivoPublicaciones, archivoMetricas);
                break;
            case 'C':
                consultaPorTipoContenido(archivoPublicaciones, archivoMetricas);
                break;
            case 'D':
                consultaPorCommunityManager(archivoPublicaciones, archivoMetricas);
                break;
            case 'E':
                consultaPorRangoInteracciones(archivoPublicaciones, archivoMetricas);
                break;
            case 'F':
                cout << "Regresando al menu principal.\n";
                break;
            default:
                cout << "Opcion invalida.\n";
                break;
        }
    } while (opcion != 'F');
}

#endif
