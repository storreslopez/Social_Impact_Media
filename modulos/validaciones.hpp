#ifndef VALIDACIONES_HPP
#define VALIDACIONES_HPP

#include <iostream>
#include <limits>
#include <cstring>
#include <cctype>

using namespace std;

inline void limpiarBufferEntrada() {
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

inline bool cadenaVaciaOEspacios(const char texto[]) {
    int i = 0;
    while (texto[i] != '\0') {
        if (!isspace(static_cast<unsigned char>(texto[i]))) {
            return false;
        }
        i++;
    }
    return true;
}

inline bool cadenasIgualesIgnorandoMayusculas(const char izquierda[], const char derecha[]) {
    int i = 0;
    while (izquierda[i] != '\0' && derecha[i] != '\0') {
        char a = static_cast<char>(tolower(static_cast<unsigned char>(izquierda[i])));
        char b = static_cast<char>(tolower(static_cast<unsigned char>(derecha[i])));
        if (a != b) {
            return false;
        }
        i++;
    }
    return izquierda[i] == '\0' && derecha[i] == '\0';
}

inline int leerEntero(const char mensaje[]) {
    int valor;
    while (true) {
        cout << mensaje;
        cin >> valor;

        if (!cin.fail()) {
            limpiarBufferEntrada();
            return valor;
        }

        cout << "Entrada inválida. Debe ingresar un número entero.\n";
        cin.clear();
        limpiarBufferEntrada();
    }
}

inline int leerEnteroMinimo(const char mensaje[], int minimo) {
    int valor;
    while (true) {
        valor = leerEntero(mensaje);
        if (valor >= minimo) {
            return valor;
        }
        cout << "Valor fuera de rango. Debe ser mayor o igual a " << minimo << ".\n";
    }
}

inline int leerEnteroRango(const char mensaje[], int minimo, int maximo) {
    int valor;
    while (true) {
        valor = leerEntero(mensaje);
        if (valor >= minimo && valor <= maximo) {
            return valor;
        }
        cout << "Valor fuera de rango. Debe estar entre " << minimo << " y " << maximo << ".\n";
    }
}

inline double leerDoubleMinimo(const char mensaje[], double minimo) {
    double valor;
    while (true) {
        cout << mensaje;
        cin >> valor;

        if (!cin.fail()) {
            limpiarBufferEntrada();
            if (valor >= minimo) {
                return valor;
            }
            cout << "Valor fuera de rango. Debe ser mayor o igual a " << minimo << ".\n";
        } else {
        cout << "Entrada inválida. Debe ingresar un número.\n";
            cin.clear();
            limpiarBufferEntrada();
        }
    }
}

inline void leerNombre(char destino[], int tamanio, const char mensaje[]) {
    while (true) {
        cout << mensaje;
        cin.getline(destino, tamanio);

        if (cin.fail()) {
            cout << "El texto excede el límite permitido. Intente nuevamente.\n";
            cin.clear();
            limpiarBufferEntrada();
            continue;
        }

        if (!cadenaVaciaOEspacios(destino)) {
            return;
        }

        cout << "El nombre es obligatorio.\n";
    }
}

inline char leerRespuestaSiNo(const char mensaje[]) {
    char respuesta;
    while (true) {
        cout << mensaje;
        cin >> respuesta;
        limpiarBufferEntrada();
        respuesta = static_cast<char>(toupper(static_cast<unsigned char>(respuesta)));

        if (respuesta == 'S' || respuesta == 'N') {
            return respuesta;
        }

        cout << "Respuesta inválida. Escriba S o N.\n";
    }
}

#endif
