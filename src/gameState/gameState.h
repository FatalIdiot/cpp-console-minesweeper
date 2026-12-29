#pragma once

#include <windows.h>
#include <string>
#include <unordered_map>
#include <memory>

#include "iInputHandler.h"
#include "inputManager.h"
#include "windowManager.h"
#include "iScene.h"

#include "keyDefines.h"

#include "mainMenu.h"
#include "gameScene.h"
#include "explosionScene.h"

class cGameState : public IInputHandler {
    public:
        cGameState(LPCWSTR title);
        ~cGameState();

        bool mIsRunning = true;

        cInputManager mInputManager;
        cWindowManager mWindowManager;

        bool HandleInput(int key) override;

        IScene* GetActiveScene() const;
        void StartScene(std::string sceneName);

        GameSceneParams mGameParams;
        ExplosionCell* mpExplosionData = nullptr;
        vec2<int> mExplosionCenter;

    private:
        IScene* mpActiveScene = nullptr;
        std::unordered_map<std::string, std::unique_ptr<IScene>> mScenes;
};