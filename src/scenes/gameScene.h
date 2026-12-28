#pragma once

#include "iScene.h"
class cGameState;

struct GameSceneParams {
    int gridW;
    int gridH;
    int mines;
};

class cGameScene : public IScene {
    public:
        cGameScene(cGameState* gameState);

        void OnStart() override;
        void OnEnd() override;
        void Update() override;
        void RenderScene(cWindowManager& window) override;
        bool HandleInput(int key) override;

        void SetStartData(GameSceneParams params);

    private:
        cGameState* mGameState = nullptr;
        GameSceneParams mParams;
};