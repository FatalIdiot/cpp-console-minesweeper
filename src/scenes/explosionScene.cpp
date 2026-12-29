#include "explosionScene.h"
#include "gameState.h"
#include "charDefines.h"
#include "keyDefines.h"

#include <iostream>
#include <algorithm>
#include <cmath>

cExplosionScene::cExplosionScene(cGameState* gameState) {
    mpGameState = gameState;
}

void cExplosionScene::OnStart() {
    mpGameState->mInputManager.SetBlockingInput(false);
    mTimeLast = std::chrono::steady_clock::now();
} 

void cExplosionScene::OnEnd() {
    mpGameState->mInputManager.SetBlockingInput(true);
    delete[] mpGameState->mpExplosionData;
    mpGameState->mpExplosionData = nullptr;
} 

void cExplosionScene::Update() {
    ExplosionCell* pExpData = mpGameState->mpExplosionData;
    dt = std::chrono::duration<float>(std::chrono::steady_clock::now() - mTimeLast).count();

    for(int i = 0; i < mpGameState->mGameParams.gridH * mpGameState->mGameParams.gridW; i++) {
        if(pExpData[i].pos.y == mpGameState->mWindowManager.GetHeight() - 1)
            continue;

        pExpData[i].speed.y += gravity * dt;
        pExpData[i].speed += pExpData[i].acceleration;
        pExpData[i].acceleration = {0.0f, 0.0f};
        pExpData[i].pos += pExpData[i].speed * dt;
        if(pExpData[i].speed.x < 0.0f && pExpData[i].pos.x <= 0.0f) {
            pExpData[i].speed.x = std::abs(pExpData[i].speed.x) * 0.5f;
        }  else if(pExpData[i].speed.x > 0.0f && pExpData[i].pos.x >= static_cast<float>(mpGameState->mWindowManager.GetWidth() - 1)) {
            pExpData[i].speed.x = std::abs(pExpData[i].speed.x) * -1.5f;
        }
        pExpData[i].pos.x = std::clamp(pExpData[i].pos.x, 0.0f, static_cast<float>(mpGameState->mWindowManager.GetWidth() - 1));
        pExpData[i].pos.y = (pExpData[i].pos.y > mpGameState->mWindowManager.GetHeight() - 1 ?
            mpGameState->mWindowManager.GetHeight() - 1 : pExpData[i].pos.y);
    }

    mTimeLast = std::chrono::steady_clock::now();
} 

void cExplosionScene::RenderScene(cWindowManager& window) {
    ExplosionCell* pExpData = mpGameState->mpExplosionData;
    for(int i = 0; i < mpGameState->mGameParams.gridH * mpGameState->mGameParams.gridW; i++) {
        if(pExpData[i].pos.y < 0)
            continue;
        window.SetCursor(static_cast<int>(pExpData[i].pos.x), static_cast<int>(pExpData[i].pos.y));
        std::cout << "\033[" << pExpData[i].color << "m" << pExpData[i].ch << COLOR_RESET;
    }
} 

bool cExplosionScene::HandleInput(int key) {
    switch(key) {
        case KEY_ESC:
            mpGameState->StartScene("mainmenu");
            return true;
    }
    return true;
} 
