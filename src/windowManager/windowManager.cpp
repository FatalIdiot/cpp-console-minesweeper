#include "windowManager.h"

#include <iostream>
#include <algorithm>

cWindowManager::cWindowManager(LPCWSTR title) {
    SetConsoleTitleW(title);

    mhConsole = GetStdHandle(STD_OUTPUT_HANDLE);

    CONSOLE_SCREEN_BUFFER_INFO csbi;
    mhConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    if (GetConsoleScreenBufferInfo(mhConsole, &csbi)) {
        w = csbi.srWindow.Right - csbi.srWindow.Left + 1;
        h = csbi.srWindow.Bottom - csbi.srWindow.Top + 1;
    }
}

cWindowManager::~cWindowManager() {
    ClearScreen();
}

void cWindowManager::SetTitle(LPCWSTR title) {
    SetConsoleTitleW(title);
}

void cWindowManager::ClearScreen() {
    system("cls");
}

void cWindowManager::SetCursor(int x, int y) {
    COORD pos = { static_cast<SHORT>(x), static_cast<SHORT>(y) };
    SetConsoleCursorPosition(mhConsole, pos);
}

void cWindowManager::DrawRect(vec2<int> start, vec2<int> size, char symbol) {
    int startX = std::clamp(start.x, 0, w);
    int startY = std::clamp(start.y, 0, h);
    int endX = std::clamp(start.x + size.x, startX, w);
    int endY = std::clamp(start.y + size.y, startY, h);

    for(int i = startY; i < endY; i++) {
        SetCursor(startX, i);
        std::cout << std::string(endX - startX, symbol);
    }
}