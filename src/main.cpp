#include <raylib.h>
#include <raymath.h>

#include "board.hpp"
#include "snake.hpp"

static constexpr int FPS = 10;

int main(void)
{
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Snake Game");
    SetTargetFPS(FPS);

    // Object and Texture initializatons
    Board board;
    Snake snake(
        board.snakeInitPos(),
        (Vector2){1, 0} // right
    );
    // ---------------------------------------------

    while (!WindowShouldClose())
    {
        // Update Section
        snake.move();
        board.checkCollision(snake);
        // -----------------------------------------

        // Draw Section
        BeginDrawing();
            ClearBackground(RAYWHITE);
            board.draw();
            snake.draw(board);
        EndDrawing();
        // ----------------------------------------
    }

    CloseWindow();
    return 0;
}