#ifndef REPORTES_HPP
#define REPORTES_HPP

#include <iostream>
#include <fstream>
#include <iomanip>
#include "modelos.hpp"
#include "consultas.hpp"

using namespace std;

inline void imprimirEncabezadoReporteGeneral() {
    cout << fixed << setprecision(2);
    cout << left
         << setw(12) << "Red"
         << setw(24) << "Community Manager"
         << setw(11) << "Tipo"
         << right
         << setw(14) << "Interacciones"
         << setw(8) << "Clics"
         << setw(12) << "Puntaje"
         << setw(10) << "CPC"
         << setw(10) << "CPI"
         << setw(10) << "RD" << '\n';
}

inline void imprimirFilaReporteGeneral(Publicacion &publicacion, MetricaPublicacion &metrica) {
    cout << left
         << setw(12) << nombreRedSocial(publicacion.redSocial)
         << setw(24) << publicacion.communityManager
         << setw(11) << nombreTipoContenido(publicacion.tipoContenido)
         << right
         << setw(14) << publicacion.interacciones
         << setw(8) << publicacion.clics
         << setw(12) << metrica.puntajeImpacto
         << setw(10) << metrica.cpc
         << setw(10) << metrica.cpi
         << setw(10) << metrica.rentabilidadDigital << '\n';
}

inline void imprimirConsolidadoPorRed(int cantidadPorRed[], int interaccionesPorRed[], int clicsPorRed[], double inversionPorRed[], double impactoPorRed[]) {
    cout << "\nCONSOLIDADO POR RED SOCIAL\n";
    cout << left
         << setw(12) << "Red"
         << right
         << setw(12) << "Cantidad"
         << setw(16) << "Interacciones"
         << setw(10) << "Clics"
         << setw(14) << "Inversion"
         << setw(14) << "Impacto"
         << setw(14) << "RD Prom." << '\n';

    for (int red = RED_FACEBOOK; red <= RED_TIKTOK; red++) {
        double rdPromedio = 0.0;
        if (inversionPorRed[red] > 0) {
            rdPromedio = impactoPorRed[red] / inversionPorRed[red];
        }

        cout << left
             << setw(12) << nombreRedSocial(red)
             << right
             << setw(12) << cantidadPorRed[red]
             << setw(16) << interaccionesPorRed[red]
             << setw(10) << clicsPorRed[red]
             << setw(14) << inversionPorRed[red]
             << setw(14) << impactoPorRed[red]
             << setw(14) << rdPromedio << '\n';
    }
}

inline void generarReporte(const char archivoPublicaciones[], const char archivoMetricas[]) {
    ifstream archivo(archivoPublicaciones, ios::in | ios::binary);

    if (!archivo) {
        cout << "No hay publicaciones registradas.\n";
        return;
    }

    int cantidadPorRed[4] = {0, 0, 0, 0};
    int interaccionesPorRed[4] = {0, 0, 0, 0};
    int clicsPorRed[4] = {0, 0, 0, 0};
    double inversionPorRed[4] = {0.0, 0.0, 0.0, 0.0};
    double impactoPorRed[4] = {0.0, 0.0, 0.0, 0.0};
    Publicacion publicacion;

    cout << "\nREPORTE GENERAL DE PUBLICACIONES\n";
    imprimirEncabezadoReporteGeneral();

    while (archivo.read(reinterpret_cast<char*>(&publicacion), sizeof(publicacion))) {
        MetricaPublicacion metrica = obtenerMetrica(archivoMetricas, publicacion.codigoPublicacion);
        imprimirFilaReporteGeneral(publicacion, metrica);

        cantidadPorRed[publicacion.redSocial]++;
        interaccionesPorRed[publicacion.redSocial] += publicacion.interacciones;
        clicsPorRed[publicacion.redSocial] += publicacion.clics;
        inversionPorRed[publicacion.redSocial] += publicacion.inversion;
        impactoPorRed[publicacion.redSocial] += metrica.puntajeImpacto;
    }

    archivo.close();
    imprimirConsolidadoPorRed(cantidadPorRed, interaccionesPorRed, clicsPorRed, inversionPorRed, impactoPorRed);
}

#endif
