#ifndef ARCHIVOS_HPP
#define ARCHIVOS_HPP

#include <fstream>
#include "modelos.hpp"

using namespace std;

inline bool buscarPublicacionPorCodigo(const char nombreArchivo[], int codigo, Publicacion &publicacionEncontrada) {
    ifstream archivo(nombreArchivo, ios::in | ios::binary);
    if (!archivo) {
        return false;
    }

    Publicacion publicacion;
    while (archivo.read(reinterpret_cast<char*>(&publicacion), sizeof(publicacion))) {
        if (publicacion.codigoPublicacion == codigo) {
            publicacionEncontrada = publicacion;
            archivo.close();
            return true;
        }
    }

    archivo.close();
    return false;
}

inline bool existeCodigoPublicacion(const char nombreArchivo[], int codigo) {
    Publicacion publicacion;
    return buscarPublicacionPorCodigo(nombreArchivo, codigo, publicacion);
}

inline bool buscarMetricaPorCodigo(const char nombreArchivo[], int codigo, MetricaPublicacion &metricaEncontrada) {
    ifstream archivo(nombreArchivo, ios::in | ios::binary);
    if (!archivo) {
        return false;
    }

    MetricaPublicacion metrica;
    while (archivo.read(reinterpret_cast<char*>(&metrica), sizeof(metrica))) {
        if (metrica.codigoPublicacion == codigo) {
            metricaEncontrada = metrica;
            archivo.close();
            return true;
        }
    }

    archivo.close();
    return false;
}

inline bool guardarPublicacion(const char nombreArchivo[], Publicacion &publicacion) {
    ofstream archivo(nombreArchivo, ios::out | ios::app | ios::binary);
    if (!archivo) {
        return false;
    }

    archivo.write(reinterpret_cast<char*>(&publicacion), sizeof(publicacion));
    bool escrituraCorrecta = !archivo.fail();
    archivo.close();
    return escrituraCorrecta;
}

inline bool guardarMetrica(const char nombreArchivo[], MetricaPublicacion &metrica) {
    ofstream archivo(nombreArchivo, ios::out | ios::app | ios::binary);
    if (!archivo) {
        return false;
    }

    archivo.write(reinterpret_cast<char*>(&metrica), sizeof(metrica));
    bool escrituraCorrecta = !archivo.fail();
    archivo.close();
    return escrituraCorrecta;
}

inline bool guardarMetricaRelacionada(const char archivoPublicaciones[], const char archivoMetricas[], MetricaPublicacion &metrica) {
    if (!existeCodigoPublicacion(archivoPublicaciones, metrica.codigoPublicacion)) {
        return false;
    }

    return guardarMetrica(archivoMetricas, metrica);
}

#endif
