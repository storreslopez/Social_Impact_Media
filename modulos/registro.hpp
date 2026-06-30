#ifndef REGISTRO_HPP
#define REGISTRO_HPP

#include <iostream>
#include "modelos.hpp"
#include "validaciones.hpp"
#include "archivos.hpp"

using namespace std;

inline MetricaPublicacion calcularMetricas(Publicacion &publicacion) {
    MetricaPublicacion metrica;
    metrica.codigoPublicacion = publicacion.codigoPublicacion;
    metrica.puntajeImpacto = publicacion.interacciones * puntosPorTipoContenido(publicacion.tipoContenido);

    if (publicacion.clics > 0) {
        metrica.cpc = publicacion.inversion / publicacion.clics;
    } else {
        metrica.cpc = 0.0;
    }

    if (publicacion.interacciones > 0) {
        metrica.cpi = publicacion.inversion / publicacion.interacciones;
    } else {
        metrica.cpi = 0.0;
    }

    if (publicacion.inversion > 0) {
        metrica.rentabilidadDigital = metrica.puntajeImpacto / publicacion.inversion;
    } else {
        metrica.rentabilidadDigital = 0.0;
    }

    return metrica;
}

inline void leerPublicacionNueva(const char archivoPublicaciones[], Publicacion &publicacion) {
    while (true) {
        publicacion.codigoPublicacion = leerEnteroMinimo("Código de publicación: ", 1);
        if (!existeCodigoPublicacion(archivoPublicaciones, publicacion.codigoPublicacion)) {
            break;
        }
        cout << "Ya existe una publicación con ese código. Ingrese un código único.\n";
    }

    leerNombre(publicacion.communityManager, TAM_NOMBRE, "Community Manager: ");
    publicacion.redSocial = leerEnteroRango("Red social (1=Facebook, 2=Instagram, 3=TikTok): ", 1, 3);
    publicacion.tipoContenido = leerEnteroRango("Tipo de contenido (1=Imagen, 2=Video, 3=Historia): ", 1, 3);
    publicacion.interacciones = leerEnteroRango("Interacciones (0 a 50000): ", 0, MAX_INTERACCIONES);
    publicacion.clics = leerEnteroMinimo("Clics generados (>=0): ", 0);
    publicacion.inversion = leerDoubleMinimo("Inversion (>=0): ", 0.0);
}

inline void registrarPublicaciones(const char archivoPublicaciones[], const char archivoMetricas[]) {
    char continuar;

    do {
        Publicacion publicacion;
        leerPublicacionNueva(archivoPublicaciones, publicacion);
        MetricaPublicacion metrica = calcularMetricas(publicacion);

        if (!guardarPublicacion(archivoPublicaciones, publicacion)) {
            cout << "No fue posible guardar la publicación.\n";
        } else if (!guardarMetricaRelacionada(archivoPublicaciones, archivoMetricas, metrica)) {
            cout << "La publicación fue guardada, pero no fue posible guardar sus métricas.\n";
        } else {
            cout << "Publicación y métricas registradas correctamente.\n";
        }

        continuar = leerRespuestaSiNo("¿Desea ingresar otra publicación? (S/N): ");
    } while (continuar == 'S');
}

#endif
