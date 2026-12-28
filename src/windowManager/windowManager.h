#pragma once

#include <windows.h>

#include "types.h"

class cWindowManager {
    public:
        cWindowManager(LPCWSTR title);
        ~cWindowManager();

        int GetWidth() const { return w; }
        int GetHeight() const { return h; }

        void SetTitle(LPCWSTR title);
        void ClearScreen();
        void SetCursor(int x, int y);

        void DrawRect(vec2<int> start, vec2<int> size, char symbol);

    private:
        int w, h;
        HANDLE mhConsole;
};