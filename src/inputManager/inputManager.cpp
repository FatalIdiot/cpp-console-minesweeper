#include <conio.h>

#include "inputManager.h"

cInputManager::cInputManager() {}
cInputManager::~cInputManager() {}

void cInputManager::ProcessInput(IInputHandler& handler, IInputHandler& game) {
    int ch = 0;
    if(mIsBlocking) {
        do {
            ch = _getch();
        } while(!handler.HandleInput(ch) && !game.HandleInput(ch));
    } else {
        while(_kbhit()) {
            ch = _getch();
            handler.HandleInput(ch);
        }
    }
}

void cInputManager::SetBlockingInput(bool blocking) {
    mIsBlocking = blocking;
}