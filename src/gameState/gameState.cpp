#include "gameState.h"

cGameState::cGameState(LPCWSTR title) :
    mInputManager(), mWindowManager(title)
{
    mScenes["mainmenu"] = std::make_unique<cMainMenuScene>(this);
    mScenes["game"] = std::make_unique<cGameScene>(this);
    mScenes["explode"] = std::make_unique<cExplosionScene>(this);
    StartScene("mainmenu");
}
cGameState::~cGameState() {
    delete[] mpExplosionData;
}

bool cGameState::HandleInput(int key) {
    switch(key) {
        case KEY_ESC:
            mIsRunning = false;
            return true;
        default:
            return false;
    }
}

IScene* cGameState::GetActiveScene() const {
    return mpActiveScene;
}

void cGameState::StartScene(std::string sceneName) {
    if(mpActiveScene != nullptr)
        mpActiveScene->OnEnd();
    mpActiveScene = mScenes[sceneName].get();
    mpActiveScene->OnStart();
}