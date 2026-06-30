#ifndef ESTADISTICAS_HPP
#define ESTADISTICAS_HPP

#include <iostream>
#include <fstream>
#include <iomanip>
#include <cstring>
#include "modelos.hpp"
#include "consultas.hpp"
#include "validaciones.hpp"

using namespace std;

inline int contarPublicacionesCommunityManager(const char archivoPublicaciones[], const char nombre[]) {
    ifstream archivo(archivoPublicaciones, ios::in | ios::binary);
    if (!archivo) {
        return 0;
    }

    int contador = 0;
    Publicacion publicacion;
    while (archivo.read(reinterpret_cast<char*>(&publicacion), sizeof(publicacion))) {
        if (cadenasIgualesIgnorandoMayusculas(publicacion.communityManager, nombre)) {
            contador++;
        }
    }

    archivo.close();
    return contador;
}

inline void mostrarEstadisticas(const char archivoPublicaciones[], const char archivoMetricas[]) {
    ifstream archivo(archivoPublicaciones, ios::in | ios::binary);

    if (!archivo) {
        cout << "No hay publicaciones registradas.\n";
        return;
    }

    int cantidadPorRed[4] = {0, 0, 0, 0};
    int cantidadPorTipo[4] = {0, 0, 0, 0};
    int interaccionesPorTipo[4] = {0, 0, 0, 0};
    double impactoPorRed[4] = {0.0, 0.0, 0.0, 0.0};
    double impactoPorTipo[4] = {0.0, 0.0, 0.0, 0.0};
    int totalPublicaciones = 0;
    bool hayPublicaciones = false;
    Publicacion publicacionMayorInteracciones;
    MetricaPublicacion metricaMayorInteracciones;
    char communityManagerMayor[TAM_NOMBRE] = "";
    int cantidadMayorCommunityManager = 0;
    Publicacion publicacion;

    while (archivo.read(reinterpret_cast<char*>(&publicacion), sizeof(publicacion))) {
        MetricaPublicacion metrica = obtenerMetrica(archivoMetricas, publicacion.codigoPublicacion);

        cantidadPorRed[publicacion.redSocial]++;
        impactoPorRed[publicacion.redSocial] += metrica.puntajeImpacto;
        cantidadPorTipo[publicacion.tipoContenido]++;
        interaccionesPorTipo[publicacion.tipoContenido] += publicacion.interacciones;
        impactoPorTipo[publicacion.tipoContenido] += metrica.puntajeImpacto;
        totalPublicaciones++;

        if (!hayPublicaciones || publicacion.interacciones > publicacionMayorInteracciones.interacciones) {
            publicacionMayorInteracciones = publicacion;
            metricaMayorInteracciones = metrica;
        }

        int cantidadActualCommunityManager = contarPublicacionesCommunityManager(archivoPublicaciones, publicacion.communityManager);
        if (cantidadActualCommunityManager > cantidadMayorCommunityManager) {
            cantidadMayorCommunityManager = cantidadActualCommunityManager;
            strcpy(communityManagerMayor, publicacion.communityManager);
        }

        hayPublicaciones = true;
    }

    archivo.close();

    if (!hayPublicaciones) {
        cout << "No hay publicaciones registradas.\n";
        return;
    }

    int redMayorPublicaciones = RED_FACEBOOK;
    for (int red = RED_INSTAGRAM; red <= RED_TIKTOK; red++) {
        if (cantidadPorRed[red] > cantidadPorRed[redMayorPublicaciones]) {
            redMayorPublicaciones = red;
        }
    }

    cout << fixed << setprecision(2);
    cout << "\nESTADISTICAS\n";
    cout << "a) Red social con mas publicaciones: " << nombreRedSocial(redMayorPublicaciones)
         << " (" << cantidadPorRed[redMayorPublicaciones] << " publicaciones)"
         << ", Impacto Total: " << impactoPorRed[redMayorPublicaciones] << '\n';

    cout << "b) Publicacion con mayor numero de interacciones:\n";
    cout << "   Community Manager: " << publicacionMayorInteracciones.communityManager << '\n';
    cout << "   Red social: " << nombreRedSocial(publicacionMayorInteracciones.redSocial) << '\n';
    cout << "   Tipo de contenido: " << nombreTipoContenido(publicacionMayorInteracciones.tipoContenido) << '\n';
    cout << "   Rentabilidad Digital (RD): " << metricaMayorInteracciones.rentabilidadDigital << '\n';

    cout << "c) Impacto Total y promedio de interacciones por tipo de contenido:\n";
    cout << left
         << setw(12) << "Tipo"
         << right
         << setw(16) << "Impacto Total"
         << setw(22) << "Prom. Interacciones" << '\n';
    for (int tipo = TIPO_IMAGEN; tipo <= TIPO_HISTORIA; tipo++) {
        double promedioInteracciones = 0.0;
        if (cantidadPorTipo[tipo] > 0) {
            promedioInteracciones = static_cast<double>(interaccionesPorTipo[tipo]) / cantidadPorTipo[tipo];
        }

        cout << left
             << setw(12) << nombreTipoContenido(tipo)
             << right
             << setw(16) << impactoPorTipo[tipo]
             << setw(22) << promedioInteracciones << '\n';
    }

    cout << "d) Community Manager con mas publicaciones: " << communityManagerMayor
         << " (" << cantidadMayorCommunityManager << " publicaciones)\n";

    cout << "e) Porcentaje de participacion por red social:\n";
    cout << left
         << setw(12) << "Red"
         << right
         << setw(14) << "Publicaciones"
         << setw(14) << "Porcentaje" << '\n';
    for (int red = RED_FACEBOOK; red <= RED_TIKTOK; red++) {
        double porcentaje = 0.0;
        if (totalPublicaciones > 0) {
            porcentaje = (static_cast<double>(cantidadPorRed[red]) * 100.0) / totalPublicaciones;
        }

        cout << left
             << setw(12) << nombreRedSocial(red)
             << right
             << setw(14) << cantidadPorRed[red]
             << setw(13) << porcentaje << "%\n";
    }
}

#endif
