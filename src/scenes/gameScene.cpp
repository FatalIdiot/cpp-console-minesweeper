#include <iostream>

#include "keyDefines.h"
#include "gameState.h"
#include "gameScene.h"

cGameScene::cGameScene(cGameState* gameState) {
    mGameState = gameState;
}

void cGameScene::OnStart() {
    mParams = mGameState->mGameParams;
}

void cGameScene::OnEnd() {

}

void cGameScene::Update() {

}

void cGameScene::RenderScene(cWindowManager& window) {
    std::cout << mParams.gridW << ' ' << mParams.gridH << ' ' << mParams.mines;
}

bool cGameScene::HandleInput(int key) {
    switch(key) {
        case KEY_ESC:
            mGameState->StartScene("mainmenu");
            return true;
        default:
            return false;
    }
}

void cGameScene::SetStartData(GameSceneParams params) {

}