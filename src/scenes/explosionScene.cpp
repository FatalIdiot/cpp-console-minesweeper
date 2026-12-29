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
    mStartTime = std::chrono::steady_clock::now();

    const float halfRad = blastEffectRadius / 2;
    for(int i = mpGameState->mExplosionCenter.y - halfRad; i <= mpGameState->mExplosionCenter.y + halfRad; i++) {
        for(int j = mpGameState->mExplosionCenter.x - halfRad; j <= mpGameState->mExplosionCenter.x + halfRad; j++) {
            int y = std::clamp(i, 0, mpGameState->mWindowManager.GetHeight());
            int x = std::clamp(j, 0, mpGameState->mWindowManager.GetWidth());
            if(x == mpGameState->mExplosionCenter.x && y == mpGameState->mExplosionCenter.y)
                continue;
            vec2<int> dist{ x - mpGameState->mExplosionCenter.x, y - mpGameState->mExplosionCenter.y };
            if(std::sqrt(dist.x * dist.x + dist.y * dist.y) < halfRad)
                mBlastParticles.push_front({ static_cast<float>(x), static_cast<float>(y) });
        }
    }
} 

void cExplosionScene::OnEnd() {
    mpGameState->mInputManager.SetBlockingInput(true);
    delete[] mpGameState->mpExplosionData;
    mpGameState->mpExplosionData = nullptr;
    mBlastParticles.clear();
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

    for(auto& particle : mBlastParticles) {
        vec2<float> dist{ 
            particle.x - static_cast<float>(mpGameState->mExplosionCenter.x),
            particle.y - static_cast<float>(mpGameState->mExplosionCenter.y) 
        };
        float len = std::sqrt(dist.x * dist.x + dist.y * dist.y);
        vec2<float> norm{
            dist.x / len,
            dist.y / len
        };
        particle += norm * blastEffectSpeed * dt;
    }
    if(std::chrono::duration<float>(std::chrono::steady_clock::now() - mStartTime).count() > blastEffectLifeTime)
        mBlastParticles.clear();
} 

void cExplosionScene::RenderScene(cWindowManager& window) {
    float blastStages = 6.0f;
    float blastStageTime = blastEffectLifeTime / blastStages;
    int stage = static_cast<int>(std::floor(std::chrono::duration<float>(std::chrono::steady_clock::now() - mStartTime).count() 
        / blastStageTime));
    for(auto& particle : mBlastParticles) {
        window.SetCursor(static_cast<int>(particle.x), static_cast<int>(particle.y));
        switch(stage) {
            case 0:
                std::cout << COLOR(COLOR_YELLOW) << (char)CHAR_SMOKE_FULL << COLOR_RESET;
                break;
            case 1:
                std::cout << COLOR(COLOR_YELLOW) << (char)CHAR_SMOKE_STRONG << COLOR_RESET;
                break;
            case 2:
                std::cout << COLOR(COLOR_YELLOW) << (char)CHAR_SMOKE_HALF << COLOR_RESET;
                break;
            case 3:
                std::cout << COLOR(COLOR_YELLOW) << (char)CHAR_SMOKE_LOW << COLOR_RESET;
                break;
            case 4:
                std::cout << COLOR(COLOR_YELLOW) << (char)CHAR_SMOKE_FADING << COLOR_RESET;
                break;
            case 5:
                std::cout << COLOR(COLOR_YELLOW) << (char)CHAR_SMOKE_FULL_DOT << COLOR_RESET;
                break;
            case 6:
                std::cout << COLOR(COLOR_YELLOW) << (char)CHAR_SMOKE_DOT << COLOR_RESET;
                break;
            default:
                continue;
        }
    }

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
