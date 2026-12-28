#include "windowManager.h"
#include "gameState.h"

#include "iScene.h"

int main() {
    cGameState game{L"Minesweeper"};

    while(game.mIsRunning) {
        game.GetActiveScene()->Update();

        game.mWindowManager.ClearScreen();
        game.GetActiveScene()->RenderScene(game.mWindowManager);

        game.mInputManager.ProcessInput(*(game.GetActiveScene()), game);
    }

    return 0;
}