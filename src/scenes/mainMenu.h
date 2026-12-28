#pragma once

#include "iScene.h"
class cGameState;
struct GameSceneParams;

enum class GameModes {
    NOVICE = 0,
    AMATURE = 1,
    PRO = 2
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
        int selectedMode = 0;
        cGameState* mGameState = nullptr;

        GameSceneParams GetSelectedParams();
};