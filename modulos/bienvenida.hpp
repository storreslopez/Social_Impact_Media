#ifndef BIENVENIDA_HPP
#define BIENVENIDA_HPP

#include <iostream>
#include <windows.h>

using namespace std;

const int ANCHO_INTERNO_BIENVENIDA = 70;

inline void colorConsola(WORD color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

inline void pausaVisual(int milisegundos) {
    Sleep(milisegundos);
}

inline void lineaColor(WORD color, const char texto[]) {
    colorConsola(color);
    cout << texto << '\n';
}

inline void imprimirEspacios(int cantidad) {
    while (cantidad > 0) {
        cout << ' ';
        cantidad--;
    }
}

inline void imprimirRepetido(const char texto[], int cantidad) {
    while (cantidad > 0) {
        cout << texto;
        cantidad--;
    }
}

inline int anchoVisibleUtf8(const char texto[]) {
    int ancho = 0;
    int i = 0;

    while (texto[i] != '\0') {
        unsigned char caracter = static_cast<unsigned char>(texto[i]);
        // Cuenta solo el primer byte visible, ya que en UTF-8 las tildes y la ñ ocupan varios bytes.
        if ((caracter & 0xC0) != 0x80) {
            ancho++;
        }
        i++;
    }

    return ancho;
}

inline void imprimirBordeSuperiorBienvenida() {
    cout << "╔";
    imprimirRepetido("═", ANCHO_INTERNO_BIENVENIDA);
    cout << "╗\n";
}

inline void imprimirSeparadorBienvenida() {
    cout << "╠";
    imprimirRepetido("═", ANCHO_INTERNO_BIENVENIDA);
    cout << "╣\n";
}

inline void imprimirBordeInferiorBienvenida() {
    cout << "╚";
    imprimirRepetido("═", ANCHO_INTERNO_BIENVENIDA);
    cout << "╝\n";
}

inline void imprimirFilaBienvenida(const char texto[], WORD colorTexto) {
    int anchoTexto = anchoVisibleUtf8(texto);
    int espaciosRestantes = ANCHO_INTERNO_BIENVENIDA - anchoTexto;

    if (espaciosRestantes < 0) {
        espaciosRestantes = 0;
    }

    colorConsola(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << "║";
    colorConsola(colorTexto);
    cout << texto;
    imprimirEspacios(espaciosRestantes);
    colorConsola(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << "║\n";
}

inline void imprimirFilaCentradaBienvenida(const char texto[], WORD colorTexto) {
    int anchoTexto = anchoVisibleUtf8(texto);
    int espaciosTotales = ANCHO_INTERNO_BIENVENIDA - anchoTexto;
    int espaciosIzquierda = 0;
    int espaciosDerecha = 0;

    if (espaciosTotales > 0) {
        espaciosIzquierda = espaciosTotales / 2;
        espaciosDerecha = espaciosTotales - espaciosIzquierda;
    }

    colorConsola(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << "║";
    imprimirEspacios(espaciosIzquierda);
    colorConsola(colorTexto);
    cout << texto;
    imprimirEspacios(espaciosDerecha);
    colorConsola(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << "║\n";
}

inline void mostrarIntegrante(const char nombre[], const char codigo[]) {
    const char etiquetaCodigo[] = "Código: ";
    int anchoContenido = anchoVisibleUtf8(nombre) + 2 + anchoVisibleUtf8(etiquetaCodigo) + anchoVisibleUtf8(codigo);
    int espaciosTotales = ANCHO_INTERNO_BIENVENIDA - anchoContenido;
    int espaciosIzquierda = 0;
    int espaciosDerecha = 0;

    if (espaciosTotales > 0) {
        espaciosIzquierda = espaciosTotales / 2;
        espaciosDerecha = espaciosTotales - espaciosIzquierda;
    }

    colorConsola(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << "║";
    imprimirEspacios(espaciosIzquierda);
    colorConsola(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << nombre;
    colorConsola(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    cout << "  " << etiquetaCodigo;
    colorConsola(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << codigo;
    imprimirEspacios(espaciosDerecha);
    colorConsola(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << "║\n";
}

inline void mostrarBienvenida() {
    colorConsola(FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    cout << "\n";
    imprimirBordeSuperiorBienvenida();
    pausaVisual(40);
    imprimirFilaBienvenida("", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    pausaVisual(40);

    imprimirFilaCentradaBienvenida("███████╗ ██████╗  ██████╗██╗ █████╗ ██╗", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    imprimirFilaCentradaBienvenida("██╔════╝██╔═══██╗██╔════╝██║██╔══██╗██║", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    imprimirFilaCentradaBienvenida("███████╗██║   ██║██║     ██║███████║██║", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    imprimirFilaCentradaBienvenida("╚════██║██║   ██║██║     ██║██╔══██║██║", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    imprimirFilaCentradaBienvenida("███████║╚██████╔╝╚██████╗██║██║  ██║███████╗", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    imprimirFilaCentradaBienvenida("╚══════╝ ╚═════╝  ╚═════╝╚═╝╚═╝  ╚═╝╚══════╝", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);

    imprimirFilaBienvenida("", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    imprimirFilaCentradaBienvenida("IMPACT MEDIA S.A.", FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    imprimirFilaCentradaBienvenida("CONTROL DE CAMPAÑAS EN REDES SOCIALES", FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    imprimirFilaBienvenida("", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    imprimirSeparadorBienvenida();

    imprimirFilaBienvenida("  Sistema de consola para registrar publicaciones, calcular métricas,", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    imprimirFilaBienvenida("  consultar rendimiento, consolidar reportes y analizar el impacto", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
    imprimirFilaBienvenida("  digital de campañas en Facebook, Instagram y TikTok.", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);

    imprimirFilaCentradaBienvenida("EQUIPO", FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);

    mostrarIntegrante("Santiago Torres Lopez", "0222520001");
    mostrarIntegrante("Andrea Roa Buelvas", "0222520025");
    mostrarIntegrante("Nellys Guerrero López", "0222520022");
    mostrarIntegrante("William Mosquera Gulloso", "0222520036");
    mostrarIntegrante("Miguel Puentes Peñaranda", "0222520011");

    imprimirSeparadorBienvenida();
    imprimirFilaCentradaBienvenida("Archivos Binarios  •  Métricas automáticas  •  Reportes", FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    imprimirBordeInferiorBienvenida();
    cout << "\n";

    colorConsola(FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE | FOREGROUND_INTENSITY);
}

#endif
