#pragma once

#include "iScene.h"
#include "gameState.h"

enum class GameModes {
    NOVICE = 0,
    AMATURE,
    PRO
};

class cMainMenuScene : public IScene {
    public:
        cMainMenuScene(cGameState* gameState);

        void OnStart() override;
        void OnEnd() override;
        void Update() override;
        void RenderScene(cWindowManager& window) override;
        bool HandleInput(int key) override;

    private:
        short selectedMode = 0;
        cGameState* mGameState = nullptr;
};