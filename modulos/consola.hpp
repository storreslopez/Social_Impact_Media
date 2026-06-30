#ifndef CONSOLA_HPP
#define CONSOLA_HPP

#include <windows.h>

inline void configurarConsolaEspanol() {
    SetConsoleOutputCP(CP_UTF8);
    SetConsoleCP(CP_UTF8);
}

#endif
