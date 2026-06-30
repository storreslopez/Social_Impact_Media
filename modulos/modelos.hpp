#ifndef MODELOS_HPP
#define MODELOS_HPP

const int TAM_NOMBRE = 60;
const int RED_FACEBOOK = 1;
const int RED_INSTAGRAM = 2;
const int RED_TIKTOK = 3;
const int TIPO_IMAGEN = 1;
const int TIPO_VIDEO = 2;
const int TIPO_HISTORIA = 3;
const int MAX_INTERACCIONES = 50000;

const char ARCHIVO_PUBLICACIONES[] = "publicaciones.dat";
const char ARCHIVO_METRICAS[] = "metricas_publicacion.dat";

struct Publicacion {
    int codigoPublicacion;
    char communityManager[TAM_NOMBRE];
    int redSocial;
    int tipoContenido;
    int interacciones;
    int clics;
    double inversion;
};

struct MetricaPublicacion {
    int codigoPublicacion;
    double puntajeImpacto;
    double cpc;
    double cpi;
    double rentabilidadDigital;
};

inline const char* nombreRedSocial(int redSocial) {
    switch (redSocial) {
        case RED_FACEBOOK:
            return "Facebook";
        case RED_INSTAGRAM:
            return "Instagram";
        case RED_TIKTOK:
            return "TikTok";
        default:
            return "Desconocida";
    }
}

inline const char* nombreTipoContenido(int tipoContenido) {
    switch (tipoContenido) {
        case TIPO_IMAGEN:
            return "Imagen";
        case TIPO_VIDEO:
            return "Video";
        case TIPO_HISTORIA:
            return "Historia";
        default:
            return "Desconocido";
    }
}

inline int puntosPorTipoContenido(int tipoContenido) {
    switch (tipoContenido) {
        case TIPO_IMAGEN:
            return 2;
        case TIPO_VIDEO:
            return 5;
        case TIPO_HISTORIA:
            return 3;
        default:
            return 0;
    }
}

#endif
