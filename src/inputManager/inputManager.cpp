#include <conio.h>

#include "inputManager.h"

cInputManager::cInputManager() {}
cInputManager::~cInputManager() {}

void cInputManager::ProcessInput(IInputHandler& handler, IInputHandler& game) {
    int ch = 0;
    do {
        ch = _getch();
    } while(!handler.HandleInput(ch) && !game.HandleInput(ch));
}