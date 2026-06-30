#include <iostream>
#include <fstream>
#include <cmath>
#include "../modulos/modelos.hpp"
#include "../modulos/archivos.hpp"

using namespace std;

int pruebasEjecutadas = 0;
int pruebasFallidas = 0;

void verificar(const char nombre[], bool condicion) {
    pruebasEjecutadas++;
    if (condicion) {
        cout << "[OK] " << nombre << '\n';
    } else {
        pruebasFallidas++;
        cout << "[ERROR] " << nombre << '\n';
    }
}

bool casiIgual(double izquierda, double derecha) {
    return fabs(izquierda - derecha) < 0.0001;
}

int contarPublicaciones(const char archivoPublicaciones[]) {
    ifstream archivo(archivoPublicaciones, ios::in | ios::binary);
    int contador = 0;
    Publicacion publicacion;
    while (archivo.read(reinterpret_cast<char*>(&publicacion), sizeof(publicacion))) {
        contador++;
    }
    archivo.close();
    return contador;
}

int contarMetricas(const char archivoMetricas[]) {
    ifstream archivo(archivoMetricas, ios::in | ios::binary);
    int contador = 0;
    MetricaPublicacion metrica;
    while (archivo.read(reinterpret_cast<char*>(&metrica), sizeof(metrica))) {
        contador++;
    }
    archivo.close();
    return contador;
}

bool todasLasMetricasTienenPublicacion(const char archivoPublicaciones[], const char archivoMetricas[]) {
    ifstream archivo(archivoMetricas, ios::in | ios::binary);
    MetricaPublicacion metrica;
    Publicacion publicacion;

    while (archivo.read(reinterpret_cast<char*>(&metrica), sizeof(metrica))) {
        if (!buscarPublicacionPorCodigo(archivoPublicaciones, metrica.codigoPublicacion, publicacion)) {
            archivo.close();
            return false;
        }
    }

    archivo.close();
    return true;
}

int main() {
    const char archivoPublicaciones[] = "publicaciones.dat";
    const char archivoMetricas[] = "metricas_publicacion.dat";
    Publicacion publicacion;
    MetricaPublicacion metrica;

    verificar("se registraron 3 publicaciones validas", contarPublicaciones(archivoPublicaciones) == 3);
    verificar("se registraron 3 metricas relacionadas", contarMetricas(archivoMetricas) == 3);
    verificar("sin metricas huerfanas", todasLasMetricasTienenPublicacion(archivoPublicaciones, archivoMetricas));
    verificar("existe codigo 101", buscarPublicacionPorCodigo(archivoPublicaciones, 101, publicacion));
    verificar("codigo duplicado no creo registro extra", contarPublicaciones(archivoPublicaciones) == 3);

    buscarMetricaPorCodigo(archivoMetricas, 101, metrica);
    verificar("metrica 101 puntaje", casiIgual(metrica.puntajeImpacto, 500.0));
    verificar("metrica 101 CPC", casiIgual(metrica.cpc, 5.0));
    verificar("metrica 101 CPI", casiIgual(metrica.cpi, 0.5));
    verificar("metrica 101 RD", casiIgual(metrica.rentabilidadDigital, 10.0));

    buscarMetricaPorCodigo(archivoMetricas, 102, metrica);
    verificar("metrica 102 puntaje cero", casiIgual(metrica.puntajeImpacto, 0.0));
    verificar("metrica 102 CPC cero", casiIgual(metrica.cpc, 0.0));
    verificar("metrica 102 CPI cero", casiIgual(metrica.cpi, 0.0));
    verificar("metrica 102 RD cero", casiIgual(metrica.rentabilidadDigital, 0.0));

    buscarMetricaPorCodigo(archivoMetricas, 103, metrica);
    verificar("metrica 103 puntaje", casiIgual(metrica.puntajeImpacto, 600.0));
    verificar("metrica 103 CPC", casiIgual(metrica.cpc, 5.0));
    verificar("metrica 103 CPI", casiIgual(metrica.cpi, 0.5));
    verificar("metrica 103 RD", casiIgual(metrica.rentabilidadDigital, 6.0));

    cout << "\nPruebas E2E de datos ejecutadas: " << pruebasEjecutadas << '\n';
    cout << "Pruebas E2E de datos fallidas: " << pruebasFallidas << '\n';

    if (pruebasFallidas != 0) {
        return 1;
    }

    return 0;
}
