#pragma once

#include "iScene.h"
#include "gameState.h"

class cTestScene : public IScene {
    public:
        cTestScene(cGameState* gameState);

        void OnStart() override;
        void OnEnd() override;
        void Update() override;
        void RenderScene(cWindowManager& window) override;
        bool HandleInput(int key) override;

    private:
        cGameState* mGameState = nullptr;
};