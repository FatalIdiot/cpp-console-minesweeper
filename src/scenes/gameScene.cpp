#include <iostream>
#include <cstdlib>
#include <ctime>
#include <string>
#include <algorithm>

#include "keyDefines.h"
#include "charDefines.h"
#include "gameState.h"
#include "gameScene.h"
#include "explosionScene.h"

cGameScene::cGameScene(cGameState* gameState) {
    mpGameState = gameState;
}

void cGameScene::OnStart() {
    std::srand(std::time({}));

    mParams = mpGameState->mGameParams;

    mGameStage = GameStage::PLAYING;
    mClosedCells = mParams.gridH * mParams.gridW;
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
            if(mpCellGrid[i * mParams.gridW + j].hasMine)
                continue;
            int count = 0;
            for(int h = i - 1; h < i + 2; h++) {
                if(h < 0 || h >= mParams.gridH - 1)
                    continue;
                for(int k = j - 1; k < j + 2; k++) {
                    if(k < 0 || k >= mParams.gridW - 1)
                        continue;
                    if(mpCellGrid[h * mParams.gridW + k].hasMine) count++;
                }
            }
            mpCellGrid[i * mParams.gridW + j].minesCount = count;
        }
    }
}

void cGameScene::OnEnd() {
    delete[] mpCellGrid;
}

void cGameScene::Update() {
    if(mGameStage == GameStage::PLAYING && mClosedCells <= mParams.mines) {
        mGameStage = GameStage::WON;
    }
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
    if(mGameStage == GameStage::WON) {
        switch(key) {
            case KEY_ESC:
                mpGameState->StartScene("mainmenu");
                return true;
        }
        return false;
    }

    int cursorX = mCursorPos.x;
    int cursorY = mCursorPos.y;
    int cursorIndx = mCursorPos.y * mParams.gridW + mCursorPos.x;
    switch(key) {
        case KEY_ESC:
            mpGameState->StartScene("mainmenu");
            return true;
        case KEY_ENTER:
            if(mpCellGrid[cursorIndx].isOpen)
                return true;
            mpCellGrid[cursorIndx].isFlagged = 
                !mpCellGrid[cursorIndx].isFlagged;
            return true;
        case KEY_SPACE:
            OpenCell(mpCellGrid[cursorIndx], mCursorPos);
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
    if(mGameStage == GameStage::WON) {
        window.SetCursor(coords.x + drawOffsetX, coords.y + drawOffsetY);
        std::cout << COLOR(COLOR_GREEN) << (char)CHAR_FLAG;
        return;
    }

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

    if(cell.isOpen && cell.hasMine) {
        std::cout << COLOR(COLOR_RED) << (char)CHAR_MINE << COLOR_RESET;
    } else if(cell.isOpen && cell.minesCount == 0) {
        std::cout << cursorColor << (char)CHAR_DOT << COLOR_RESET;
        return;
    } else {
        std::cout << cursorColor << cell.minesCount;
    }
}

void cGameScene::OpenCell(GameCell& cell, vec2<int> coords) {
    if(cell.isOpen || cell.isFlagged)
        return;

    if(cell.hasMine)
        LoseGame();

    mClosedCells--;
    
    cell.isOpen = true;
    cell.isFlagged = false;
    if(cell.minesCount == 0 && 
        !cell.hasMine
    )
        RevealCells(cell, coords);
}

void cGameScene::RevealCells(GameCell& cell, vec2<int> coords) {
    for(int i = coords.y - 1; i < coords.y + 2; i++) {
        if(i < 0 || i >= mParams.gridH)
            continue;
        for(int j = coords.x - 1; j < coords.x + 2; j++) {
            if(j < 0 || j >= mParams.gridW)
                continue;
            if(mpCellGrid[i * mParams.gridW + j].isOpen)
                continue;
            if(mpCellGrid[i * mParams.gridW + j].minesCount == 0) {
                mpCellGrid[i * mParams.gridW + j].isOpen = true;
                mClosedCells--;
                RevealCells(mpCellGrid[i * mParams.gridW + j], { j, i });

                for(int h = i - 1; h < i + 2; h++) {
                    if(h < 0 || h >= mParams.gridH)
                        continue;
                    for(int k = j - 1; k < j + 2; k++) {
                        if(k < 0 || k >= mParams.gridW)
                            continue;
                        if(!mpCellGrid[h * mParams.gridW + k].hasMine && !mpCellGrid[h * mParams.gridW + k].isOpen) {
                            mpCellGrid[h * mParams.gridW + k].isOpen = true;
                            mClosedCells--;
                        }
                    }
                }
            }
        }
    }
}

void cGameScene::LoseGame() {
    mGameStage = GameStage::LOST;

    mpGameState->mExplosionCenter = { mCursorPos.x + drawOffsetX, mCursorPos.y + drawOffsetY };
    if(mpGameState->mpExplosionData != nullptr)
        delete[] mpGameState->mpExplosionData;
    mpGameState->mpExplosionData = new ExplosionCell[mParams.gridH * mParams.gridW];
    int x, y;
    char ch;
    unsigned short color;
    for(int i = 0; i < mParams.gridH * mParams.gridW; i++){
        ch = (char)CHAR_BLOCK;
        color = COLOR_WHITE;
        if(mpCellGrid[i].hasMine) {
            ch = (char)CHAR_MINE;
            color = COLOR_RED;
        } else if(mpCellGrid[i].isFlagged) {
            ch = (char)CHAR_FLAG;
            color = COLOR_GREEN;
        } else if(mpCellGrid[i].isOpen) {
            ch = (mpCellGrid[i].minesCount > 0 ? mpCellGrid[i].minesCount : (char)CHAR_DOT);
        }

        y = i / mParams.gridW;
        x = i % mParams.gridW;   

        float r = (static_cast<float>(rand()) / static_cast<float>(RAND_MAX)) * 0.2f + 0.9f;
        float forceMultX = 1.0f - static_cast<float>(x - mCursorPos.x) / static_cast<float>(mpGameState->mWindowManager.GetWidth());
        float forceMultY = 1.0f - static_cast<float>(y - mCursorPos.y) / static_cast<float>(mpGameState->mWindowManager.GetHeight());

        mpGameState->mpExplosionData[i] = {
            ch, color, 
            { static_cast<float>(x + drawOffsetX), static_cast<float>(y + drawOffsetY) }, 
            {0.0f, 0.0f}, 
            {static_cast<float>(x - mCursorPos.x) * explosionForce * forceMultX * r, static_cast<float>(y - mCursorPos.y) * explosionForce * forceMultY}
        };
    }

    mpGameState->StartScene("explode");
}