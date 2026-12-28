#pragma once

#include "iInputHandler.h"
#include "windowManager.h"

class IScene : public IInputHandler {
    public:
        virtual ~IScene() = default;

        virtual void OnStart() = 0; 
        virtual void OnEnd() = 0;
        virtual void Update() = 0;
        virtual void RenderScene(cWindowManager& window) = 0;
        virtual bool HandleInput(int key) = 0;
};