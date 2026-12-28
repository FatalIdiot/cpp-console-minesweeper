#include "gameState.h"

#include "testScene.h"
#include "mainMenu.h"

cGameState::cGameState(LPCWSTR title) :
    mInputManager(), mWindowManager(title)
{
    mScenes["test"] = std::make_unique<cTestScene>(this);
    mScenes["mainmenu"] = std::make_unique<cMainMenuScene>(this);
    StartScene("mainmenu");
}
cGameState::~cGameState() {}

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