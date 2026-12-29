#pragma once

#include "iScene.h"
#include "types.h"
class cGameState;

struct GameSceneParams {
    int gridW;
    int gridH;
    int mines;
};

enum class GameStage {
    PLAYING,
    WON,
    LOST
};

// TODOs:
// + Allocate map array (cell data structure)
// + Draw map (empty cells with offset, drawing with function using cell data)
// + Place mines randomly 
// + Implement cursor coords and movement
// + Implement cell flagging
// + Set mines counts after placing mines
// + Implement cell opening with revealing empty cells
// + Implement win condition if all cells with mines are flagged
// - Implement explosion

struct GameCell {
    bool isOpen = false;
    bool hasMine = false;
    bool isFlagged = false;
    unsigned short minesCount = 0;
};

class cGameScene : public IScene {
    public:
        cGameScene(cGameState* gameState);

        void OnStart() override;
        void OnEnd() override;
        void Update() override;
        void RenderScene(cWindowManager& window) override;
        bool HandleInput(int key) override;

    private:
        GameStage mGameStage;
        int mClosedCells;
        unsigned short drawOffsetX, drawOffsetY;

        void DrawCell(cWindowManager& window, GameCell& cell, vec2<int> coords);
        void OpenCell(GameCell& cell, vec2<int> coords);
        void RevealCells(GameCell& cell, vec2<int> coords);

        cGameState* mpGameState = nullptr;
        vec2<int> mCursorPos;
        GameSceneParams mParams;
        GameCell* mpCellGrid = nullptr;
};