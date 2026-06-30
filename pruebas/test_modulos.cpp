#include <iostream>
#include <fstream>
#include <iomanip>
#include <cmath>
#include <cstring>
#include "../modulos/modelos.hpp"
#include "../modulos/validaciones.hpp"
#include "../modulos/archivos.hpp"
#include "../modulos/registro.hpp"
#include "../modulos/consultas.hpp"
#include "../modulos/reportes.hpp"
#include "../modulos/estadisticas.hpp"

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

void prepararPublicacion(Publicacion &publicacion, int codigo, const char nombre[], int red, int tipo, int interacciones, int clics, double inversion) {
    publicacion.codigoPublicacion = codigo;
    strcpy(publicacion.communityManager, nombre);
    publicacion.redSocial = red;
    publicacion.tipoContenido = tipo;
    publicacion.interacciones = interacciones;
    publicacion.clics = clics;
    publicacion.inversion = inversion;
}

void truncarArchivoPrueba(const char nombreArchivo[]) {
    ofstream archivo(nombreArchivo, ios::out | ios::binary | ios::trunc);
    archivo.close();
}

int contarPublicacionesArchivo(const char nombreArchivo[]) {
    ifstream archivo(nombreArchivo, ios::in | ios::binary);
    int contador = 0;
    Publicacion publicacion;
    while (archivo.read(reinterpret_cast<char*>(&publicacion), sizeof(publicacion))) {
        contador++;
    }
    archivo.close();
    return contador;
}

int contarMetricasArchivo(const char nombreArchivo[]) {
    ifstream archivo(nombreArchivo, ios::in | ios::binary);
    int contador = 0;
    MetricaPublicacion metrica;
    while (archivo.read(reinterpret_cast<char*>(&metrica), sizeof(metrica))) {
        contador++;
    }
    archivo.close();
    return contador;
}

void probarCatalogos() {
    verificar("nombre red Facebook", strcmp(nombreRedSocial(RED_FACEBOOK), "Facebook") == 0);
    verificar("nombre red Instagram", strcmp(nombreRedSocial(RED_INSTAGRAM), "Instagram") == 0);
    verificar("nombre red TikTok", strcmp(nombreRedSocial(RED_TIKTOK), "TikTok") == 0);
    verificar("red desconocida", strcmp(nombreRedSocial(99), "Desconocida") == 0);
    verificar("nombre tipo Imagen", strcmp(nombreTipoContenido(TIPO_IMAGEN), "Imagen") == 0);
    verificar("nombre tipo Video", strcmp(nombreTipoContenido(TIPO_VIDEO), "Video") == 0);
    verificar("nombre tipo Historia", strcmp(nombreTipoContenido(TIPO_HISTORIA), "Historia") == 0);
    verificar("tipo desconocido", strcmp(nombreTipoContenido(99), "Desconocido") == 0);
    verificar("puntos Imagen", puntosPorTipoContenido(TIPO_IMAGEN) == 2);
    verificar("puntos Video", puntosPorTipoContenido(TIPO_VIDEO) == 5);
    verificar("puntos Historia", puntosPorTipoContenido(TIPO_HISTORIA) == 3);
    verificar("puntos tipo invalido", puntosPorTipoContenido(99) == 0);
}

void probarValidacionesTexto() {
    verificar("cadena vacia", cadenaVaciaOEspacios(""));
    verificar("cadena solo espacios", cadenaVaciaOEspacios("   "));
    verificar("cadena con contenido", !cadenaVaciaOEspacios(" Ana "));
    verificar("comparacion exacta", cadenasIgualesIgnorandoMayusculas("Luis", "Luis"));
    verificar("comparacion ignorando mayusculas", cadenasIgualesIgnorandoMayusculas("ANA MARIA", "ana maria"));
    verificar("comparacion diferente", !cadenasIgualesIgnorandoMayusculas("Ana", "Luis"));
}

void probarCalculoMetricas() {
    Publicacion publicacion;
    prepararPublicacion(publicacion, 1, "Ana", RED_FACEBOOK, TIPO_IMAGEN, 120, 10, 60.0);
    MetricaPublicacion metrica = calcularMetricas(publicacion);
    verificar("puntaje Imagen", casiIgual(metrica.puntajeImpacto, 240.0));
    verificar("CPC normal", casiIgual(metrica.cpc, 6.0));
    verificar("CPI normal", casiIgual(metrica.cpi, 0.5));
    verificar("RD normal", casiIgual(metrica.rentabilidadDigital, 4.0));

    prepararPublicacion(publicacion, 2, "Luis", RED_INSTAGRAM, TIPO_VIDEO, 7, 2, 14.0);
    metrica = calcularMetricas(publicacion);
    verificar("puntaje Video", casiIgual(metrica.puntajeImpacto, 35.0));
    verificar("RD Video", casiIgual(metrica.rentabilidadDigital, 2.5));

    prepararPublicacion(publicacion, 3, "Carla", RED_TIKTOK, TIPO_HISTORIA, 10, 5, 20.0);
    metrica = calcularMetricas(publicacion);
    verificar("puntaje Historia", casiIgual(metrica.puntajeImpacto, 30.0));

    prepararPublicacion(publicacion, 4, "Cero Clics", RED_FACEBOOK, TIPO_VIDEO, 30, 0, 90.0);
    metrica = calcularMetricas(publicacion);
    verificar("CPC cero cuando clics son cero", casiIgual(metrica.cpc, 0.0));
    verificar("CPI con interacciones positivas", casiIgual(metrica.cpi, 3.0));

    prepararPublicacion(publicacion, 5, "Cero Interacciones", RED_INSTAGRAM, TIPO_IMAGEN, 0, 8, 80.0);
    metrica = calcularMetricas(publicacion);
    verificar("puntaje cero sin interacciones", casiIgual(metrica.puntajeImpacto, 0.0));
    verificar("CPI cero cuando interacciones son cero", casiIgual(metrica.cpi, 0.0));
    verificar("CPC con inversion positiva", casiIgual(metrica.cpc, 10.0));
    verificar("RD cero con puntaje cero", casiIgual(metrica.rentabilidadDigital, 0.0));

    prepararPublicacion(publicacion, 6, "Cero Inversion", RED_TIKTOK, TIPO_HISTORIA, 50, 5, 0.0);
    metrica = calcularMetricas(publicacion);
    verificar("RD cero cuando inversion es cero", casiIgual(metrica.rentabilidadDigital, 0.0));
    verificar("CPC cero con inversion cero", casiIgual(metrica.cpc, 0.0));
    verificar("CPI cero con inversion cero", casiIgual(metrica.cpi, 0.0));
}

void probarArchivosBinariosYRelacion() {
    const char archivoPublicaciones[] = "pruebas_mod_publicaciones.dat";
    const char archivoMetricas[] = "pruebas_mod_metricas.dat";
    truncarArchivoPrueba(archivoPublicaciones);
    truncarArchivoPrueba(archivoMetricas);

    Publicacion pub1;
    Publicacion pub2;
    Publicacion encontrada;
    MetricaPublicacion metrica;
    MetricaPublicacion metricaEncontrada;
    prepararPublicacion(pub1, 101, "Ana Maria", RED_FACEBOOK, TIPO_VIDEO, 100, 10, 50.0);
    prepararPublicacion(pub2, 102, "Luis Perez", RED_INSTAGRAM, TIPO_IMAGEN, 0, 0, 0.0);

    verificar("buscar publicacion inexistente", !buscarPublicacionPorCodigo(archivoPublicaciones, 101, encontrada));
    verificar("codigo inexistente", !existeCodigoPublicacion(archivoPublicaciones, 101));
    verificar("guardar publicacion 1", guardarPublicacion(archivoPublicaciones, pub1));
    verificar("guardar publicacion 2", guardarPublicacion(archivoPublicaciones, pub2));
    verificar("conteo publicaciones", contarPublicacionesArchivo(archivoPublicaciones) == 2);
    verificar("existe codigo 101", existeCodigoPublicacion(archivoPublicaciones, 101));
    verificar("no existe codigo 999", !existeCodigoPublicacion(archivoPublicaciones, 999));
    verificar("buscar publicacion 102", buscarPublicacionPorCodigo(archivoPublicaciones, 102, encontrada));
    verificar("datos publicacion 102", encontrada.redSocial == RED_INSTAGRAM && encontrada.tipoContenido == TIPO_IMAGEN);

    metrica = calcularMetricas(pub1);
    verificar("guardar metrica relacionada existente", guardarMetricaRelacionada(archivoPublicaciones, archivoMetricas, metrica));
    verificar("buscar metrica 101", buscarMetricaPorCodigo(archivoMetricas, 101, metricaEncontrada));
    verificar("datos metrica 101", casiIgual(metricaEncontrada.puntajeImpacto, 500.0) && casiIgual(metricaEncontrada.rentabilidadDigital, 10.0));

    metrica.codigoPublicacion = 999;
    metrica.puntajeImpacto = 1.0;
    metrica.cpc = 1.0;
    metrica.cpi = 1.0;
    metrica.rentabilidadDigital = 1.0;
    verificar("rechazar metrica sin publicacion", !guardarMetricaRelacionada(archivoPublicaciones, archivoMetricas, metrica));
    verificar("conteo metricas tras rechazo", contarMetricasArchivo(archivoMetricas) == 1);

    metrica = calcularMetricas(pub2);
    verificar("guardar metrica relacionada 102", guardarMetricaRelacionada(archivoPublicaciones, archivoMetricas, metrica));
    verificar("conteo metricas final", contarMetricasArchivo(archivoMetricas) == 2);

    metricaEncontrada = obtenerMetrica(archivoMetricas, 777);
    verificar("obtener metrica inexistente con ceros", metricaEncontrada.codigoPublicacion == 777
             && casiIgual(metricaEncontrada.puntajeImpacto, 0.0)
             && casiIgual(metricaEncontrada.cpc, 0.0)
             && casiIgual(metricaEncontrada.cpi, 0.0)
             && casiIgual(metricaEncontrada.rentabilidadDigital, 0.0));
}

void probarReportesYEstadisticasSinCrash() {
    const char archivoPublicaciones[] = "pruebas_mod_reporte_publicaciones.dat";
    const char archivoMetricas[] = "pruebas_mod_reporte_metricas.dat";
    truncarArchivoPrueba(archivoPublicaciones);
    truncarArchivoPrueba(archivoMetricas);

    Publicacion publicacion;
    MetricaPublicacion metrica;
    prepararPublicacion(publicacion, 201, "Ana Maria", RED_FACEBOOK, TIPO_VIDEO, 100, 10, 50.0);
    metrica = calcularMetricas(publicacion);
    guardarPublicacion(archivoPublicaciones, publicacion);
    guardarMetricaRelacionada(archivoPublicaciones, archivoMetricas, metrica);

    prepararPublicacion(publicacion, 202, "Ana Maria", RED_TIKTOK, TIPO_HISTORIA, 200, 20, 100.0);
    metrica = calcularMetricas(publicacion);
    guardarPublicacion(archivoPublicaciones, publicacion);
    guardarMetricaRelacionada(archivoPublicaciones, archivoMetricas, metrica);

    prepararPublicacion(publicacion, 203, "Luis Perez", RED_INSTAGRAM, TIPO_IMAGEN, 0, 0, 0.0);
    metrica = calcularMetricas(publicacion);
    guardarPublicacion(archivoPublicaciones, publicacion);
    guardarMetricaRelacionada(archivoPublicaciones, archivoMetricas, metrica);

    verificar("conteo CM Ana Maria", contarPublicacionesCommunityManager(archivoPublicaciones, "ana maria") == 2);
    verificar("conteo CM inexistente", contarPublicacionesCommunityManager(archivoPublicaciones, "Nadie") == 0);

    generarReporte(archivoPublicaciones, archivoMetricas);
    mostrarEstadisticas(archivoPublicaciones, archivoMetricas);
    verificar("reporte y estadisticas ejecutan", true);
}

int main() {
    cout << "INICIO PRUEBAS DE MODULOS\n";
    probarCatalogos();
    probarValidacionesTexto();
    probarCalculoMetricas();
    probarArchivosBinariosYRelacion();
    probarReportesYEstadisticasSinCrash();

    cout << "\nPruebas ejecutadas: " << pruebasEjecutadas << '\n';
    cout << "Pruebas fallidas: " << pruebasFallidas << '\n';

    if (pruebasFallidas != 0) {
        return 1;
    }

    return 0;
}
