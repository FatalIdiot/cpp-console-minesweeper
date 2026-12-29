#pragma once

#include <chrono>

#include "types.h"
#include "iScene.h"
class cGameState;

constexpr float gravity = 50.0f;
constexpr float frameTime = 1.0f / 30.0f;
constexpr float explosionForce = 5.0f;

struct ExplosionCell {
    char ch;
    unsigned short color;
    vec2<float> pos;
    vec2<float> speed;
    vec2<float> acceleration;
};

class cExplosionScene : public IScene {
    public:
        cExplosionScene(cGameState* gameState);

        void OnStart() override; 
        void OnEnd() override;
        void Update() override;
        void RenderScene(cWindowManager& window) override;
        bool HandleInput(int key) override;
    
    private:
        cGameState* mpGameState;
        std::chrono::time_point<std::chrono::steady_clock> mTimeLast;
        float dt;
};