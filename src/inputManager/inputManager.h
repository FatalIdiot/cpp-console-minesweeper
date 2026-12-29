#pragma once

#include "iInputHandler.h"

class cInputManager {
    public:
        cInputManager();
        ~cInputManager();

        void ProcessInput(IInputHandler& handler, IInputHandler& game);
        void SetBlockingInput(bool blocking);

    private:
        bool mIsBlocking = true;
};