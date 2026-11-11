//
// Created by jeanb on 06/11/2026.
//

#include "Couleurs.h"

#ifdef _WIN32
    #include <windows.h>
#endif

namespace Couleurs {
    void activer() {
#ifdef _WIN32
        HANDLE console = GetStdHandle(STD_OUTPUT_HANDLE);
        if (console == INVALID_HANDLE_VALUE)
            return;
        DWORD mode = 0;
        if (!GetConsoleMode(console, &mode))
            return;
        SetConsoleMode(console, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
#endif
    }
}
