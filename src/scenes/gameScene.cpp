#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <algorithm>

#include "keyDefines.h"
#include "charDefines.h"
#include "gameState.h"
#include "gameScene.h"

cGameScene::cGameScene(cGameState* gameState) {
    mGameState = gameState;
}

void cGameScene::OnStart() {
    std::srand(std::time({}));

    mParams = mGameState->mGameParams;

    drawOffsetX = mGameState->mWindowManager.GetWidth() / 2 - mParams.gridW / 2;
    drawOffsetY = mGameState->mWindowManager.GetHeight() / 2 - mParams.gridH / 2;

    mCursorPos = { mParams.gridW / 2, mParams.gridH / 2 };
    mpCellGrid = new GameCell[mParams.gridW * mParams.gridH];

    for(int i = 0; i < mParams.mines; i++) {
        unsigned int pos;
        do {
            pos = std::rand() % (mParams.gridW * mParams.gridH);
        } while(mpCellGrid[pos].hasMine);
        mpCellGrid[pos].hasMine = true;
    }
}

void cGameScene::OnEnd() {
    delete mpCellGrid;
}

void cGameScene::Update() {

}

void cGameScene::RenderScene(cWindowManager& window) {    
    int x, y;
    for(int i = 0; i < mParams.gridW * mParams.gridH; i++) {
        y = i / mParams.gridW;
        x = i % mParams.gridW;   
        DrawCell(window, mpCellGrid[i], { x, y });
    }
}

bool cGameScene::HandleInput(int key) {
    int cursorX = mCursorPos.x;
    int cursorY = mCursorPos.y;
    switch(key) {
        case KEY_ESC:
            mGameState->StartScene("mainmenu");
            return true;
        case KEY_ENTER:
            mpCellGrid[mCursorPos.y * mParams.gridH + mCursorPos.x].isFlagged = true;
            return true;
        case KEY_SPACE:
            mpCellGrid[mCursorPos.y * mParams.gridH + mCursorPos.x].isOpen = true;
            return true;
        case KEY_UP:
            cursorY = std::clamp(--cursorY, 0, mParams.gridH - 1);
            mCursorPos = vec2<int>(cursorX, cursorY);
            return true;
        case KEY_DOWN:
            cursorY = std::clamp(++cursorY, 0, mParams.gridH - 1);
            mCursorPos = vec2<int>(cursorX, cursorY);
            return true;
        case KEY_LEFT:
            cursorX = std::clamp(--cursorX, 0, mParams.gridW - 1);
            mCursorPos = vec2<int>(cursorX, cursorY);
            return true;
        case KEY_RIGHT:
            cursorX = std::clamp(++cursorX, 0, mParams.gridW - 1);
            mCursorPos = vec2<int>(cursorX, cursorY);
            return true;
        default:
            return false;
    }
}

void cGameScene::DrawCell(cWindowManager& window, GameCell& cell, vec2<int> coords) {
    bool isAtCursor = mCursorPos == coords;
    std::string cursorColor = isAtCursor ? COLOR(COLOR_YELLOW) : COLOR_RESET;

    window.SetCursor(coords.x + drawOffsetX, coords.y + drawOffsetY);
    if(cell.isFlagged) {
        std::cout << (isAtCursor ? cursorColor : COLOR(COLOR_GREEN)) << (char)CHAR_FLAG;
        return;
    }
    if(!cell.isOpen) {
        std::cout << cursorColor << (char)CHAR_BLOCK;
        return;
    }

    if(cell.hasMine) {
        std::cout << COLOR(COLOR_RED) << (char)CHAR_MINE;
        return;
    } else if(cell.isOpen && cell.minesCount == 0) {
        std::cout << cursorColor << (char)CHAR_DOT;
        return;
    } else {
        std::cout << cursorColor << cell.minesCount;
    }
}