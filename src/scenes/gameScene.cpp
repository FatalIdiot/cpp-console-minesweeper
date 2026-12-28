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
    mpGameState = gameState;
}

void cGameScene::OnStart() {
    std::srand(std::time({}));

    mParams = mpGameState->mGameParams;

    drawOffsetX = mpGameState->mWindowManager.GetWidth() / 2 - mParams.gridW / 2;
    drawOffsetY = mpGameState->mWindowManager.GetHeight() / 2 - mParams.gridH / 2;

    mCursorPos = { mParams.gridW / 2, mParams.gridH / 2 };
    mpCellGrid = new GameCell[mParams.gridW * mParams.gridH];

    for(int i = 0; i < mParams.mines; i++) {
        unsigned int pos;
        do {
            pos = std::rand() % (mParams.gridW * mParams.gridH);
        } while(mpCellGrid[pos].hasMine);
        mpCellGrid[pos].hasMine = true;
    }

    for(int i = 0; i < mParams.gridH; i++) {
        for(int j = 0; j < mParams.gridW; j++) {
            if(mpCellGrid[i * mParams.gridH + j].hasMine)
                continue;
            int count = 0;
            for(int h = i - 1; h < i + 2; h++) {
                if(h < 0 || h >= mParams.gridH)
                    continue;
                for(int k = j - 1; k < j + 2; k++) {
                    if(k < 0 || k >= mParams.gridW)
                        continue;
                    if(mpCellGrid[h * mParams.gridH + k].hasMine) count++;
                }
            }
            mpCellGrid[i * mParams.gridH + j].minesCount = count;
        }
    }
}

void cGameScene::OnEnd() {
    delete[] mpCellGrid;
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
            mpGameState->StartScene("mainmenu");
            return true;
        case KEY_ENTER:
            if(mpCellGrid[mCursorPos.y * mParams.gridH + mCursorPos.x].isOpen)
                return true;
            mpCellGrid[mCursorPos.y * mParams.gridH + mCursorPos.x].isFlagged = 
                !mpCellGrid[mCursorPos.y * mParams.gridH + mCursorPos.x].isFlagged;
            return true;
        case KEY_SPACE:
            if(mpCellGrid[mCursorPos.y * mParams.gridH + mCursorPos.x].hasMine)
                mpGameState->StartScene("mainmenu");

            mpCellGrid[mCursorPos.y * mParams.gridH + mCursorPos.x].isOpen = true;
            mpCellGrid[mCursorPos.y * mParams.gridH + mCursorPos.x].isFlagged = false;
            if(mpCellGrid[mCursorPos.y * mParams.gridH + mCursorPos.x].minesCount == 0 && 
                !mpCellGrid[mCursorPos.y * mParams.gridH + mCursorPos.x].hasMine
            )
                RevealCells(mpCellGrid[mCursorPos.y * mParams.gridH + mCursorPos.x], mCursorPos);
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
    std::string cursorColor = isAtCursor ? COLOR(COLOR_CURSOR) : COLOR_RESET;

    window.SetCursor(coords.x + drawOffsetX, coords.y + drawOffsetY);
    if(cell.isFlagged) {
        std::cout << (isAtCursor ? cursorColor : COLOR(COLOR_GREEN)) << (char)CHAR_FLAG << COLOR_RESET;
        return;
    }
    if(!cell.isOpen) {
        std::cout << cursorColor << (char)CHAR_BLOCK << COLOR_RESET;
        return;
    }

    if(cell.isOpen && cell.minesCount == 0) {
        std::cout << cursorColor << (char)CHAR_DOT << COLOR_RESET;
        return;
    } else {
        std::cout << cursorColor << cell.minesCount;
    }
}

void cGameScene::RevealCells(GameCell& cell, vec2<int> coords) {
    for(int i = coords.y - 1; i < coords.y + 2; i++) {
        if(i < 0 || i >= mParams.gridH)
            continue;
        for(int j = coords.x - 1; j < coords.x + 2; j++) {
            if(j < 0 || j >= mParams.gridW)
                continue;
            if(mpCellGrid[i * mParams.gridH + j].isOpen)
                continue;
            if(mpCellGrid[i * mParams.gridH + j].minesCount == 0) {
                mpCellGrid[i * mParams.gridH + j].isOpen = true;
                RevealCells(mpCellGrid[i * mParams.gridH + j], { j, i });

                for(int h = i - 1; h < i + 2; h++) {
                    if(h < 0 || h >= mParams.gridH)
                        continue;
                    for(int k = j - 1; k < j + 2; k++) {
                        if(k < 0 || k >= mParams.gridW)
                            continue;
                        if(!mpCellGrid[h * mParams.gridH + k].hasMine)
                            mpCellGrid[h * mParams.gridH + k].isOpen = true;
                    }
                }
            }
        }
    }
}