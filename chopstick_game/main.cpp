#include <raylib.h>

#include "GameView.h"
#include "Match.h"

int main() {
    InitWindow(900, 600, "Chopstick Game");
    SetTargetFPS(60);

    Match match;

    GameView view;
    view.loadAssets();

    while (!WindowShouldClose()) {
        // 클릭을 처리해 게임 상태를 갱신한다.
        view.handleInput(match);

        // 갱신된 게임 상태를 화면에 그린다.
        BeginDrawing();
        ClearBackground(RAYWHITE);
        view.render(match);
        EndDrawing();
    }

    view.unloadAssets();
    CloseWindow();
    return 0;
}
