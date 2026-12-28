#include <iostream>

#include "gameState.h"
#include "mainMenu.h"
#include "charDefines.h"
#include "keyDefines.h"

cMainMenuScene::cMainMenuScene(cGameState* gameState) {
    mGameState = gameState;
}

void cMainMenuScene::OnStart() {
    selectedMode = 1;
}

void cMainMenuScene::OnEnd() {

}

void cMainMenuScene::Update() {

}

void cMainMenuScene::RenderScene(cWindowManager& window) {
    window.SetCursor(window.GetWidth() / 2 - 5, 1);
    std::cout << COLOR(COLOR_RED) "MINESWEEPER" COLOR_RESET;

    window.SetCursor(window.GetWidth() / 2 - 8, 4);
    std::cout << (char)174 << " ENTER | SPACE " << (char)175;

    window.SetCursor(window.GetWidth() / 2 - 5, 5);
    std::cout << "ESC to exit";

    const unsigned short offsetY = 13;
    const unsigned short containerWidth = window.GetWidth() / 3;
    const unsigned short offsetX = containerWidth / 2.5f;

    window.DrawRect({ containerWidth * selectedMode, offsetY - 1 }, { containerWidth, 5 }, CHAR_BLOCK);

    window.SetCursor(containerWidth * 0 + offsetX, offsetY); 
    std::cout << COLOR(COLOR_YELLOW) "Novice" COLOR_RESET;
    window.SetCursor(containerWidth * 0 + offsetX, offsetY + 1);
    std::cout << "9 x 9 grid";
    window.SetCursor(containerWidth * 0 + offsetX, offsetY + 2);
    std::cout << "10 mines";

    window.SetCursor(containerWidth * 1 + offsetX, offsetY);
    std::cout << COLOR(COLOR_YELLOW) "Amature" COLOR_RESET;
    window.SetCursor(containerWidth * 1 + offsetX, offsetY + 1);
    std::cout << "16 x 16 grid";
    window.SetCursor(containerWidth * 1 + offsetX, offsetY + 2);
    std::cout << "40 mines";

    window.SetCursor(containerWidth * 2 + offsetX, offsetY);
    std::cout << COLOR(COLOR_YELLOW) "Pro" COLOR_RESET;
    window.SetCursor(containerWidth * 2 + offsetX, offsetY + 1);
    std::cout << "30 x 16 grid";
    window.SetCursor(containerWidth * 2 + offsetX, offsetY + 2);
    std::cout << "99 mines";
}

bool cMainMenuScene::HandleInput(int key) {
    switch(key) {
        case KEY_LEFT:
            selectedMode = selectedMode - 1 < 0 ? 2 : selectedMode - 1 ;
            return true;
        case KEY_RIGHT:
            selectedMode = ++selectedMode % 3;
            return true;
        case KEY_ENTER:
        case KEY_SPACE:
            mGameState->mGameParams = GetSelectedParams();
            mGameState->StartScene("game");
            return true;
        default:
            return false;
    }
}

GameSceneParams cMainMenuScene::GetSelectedParams() {
    switch(selectedMode) {
        case static_cast<int>(GameModes::AMATURE):
            return { 16, 16, 40 };
        case static_cast<int>(GameModes::PRO):
            return { 30, 16, 99 };
        default:
            return { 9, 9, 10 };
    }
}