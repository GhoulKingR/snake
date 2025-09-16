#include <raylib.h>
#include <raymath.h>
#include <iostream>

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
    Snake snake(board.snakeInitPos());
    // ---------------------------------------------

    // Gameover stuff
    enum Pages {
        GAME,
        GAMEOVER
    };
    Pages currentPage = GAME;
    const char* gameoverText = "Game Over";
    const int gameoverTextPos = (screenWidth / 2) - (MeasureText(gameoverText, 59) / 2);
    const char* retryText = "Press 'R' to retry";
    const int retryTextPos = (screenWidth / 2) - (MeasureText(retryText, 23) / 2);
    // ---------------------------------------------

    // Gameplay loop
    bool stop = false;
    while (!WindowShouldClose() && !stop)
    {
        switch (currentPage)
        {
        case GAME:
            // Update Section
            snake.move();
            board.checkCollision(snake);
            if (board.checkBorders(snake) || snake.checkSelfCollide())
                currentPage = GAMEOVER;
            // -----------------------------------------

            // Draw Section
            BeginDrawing();
                ClearBackground(RAYWHITE);
                board.draw();
                snake.draw(board);
            EndDrawing();
            // ----------------------------------------
            break;
        
        case GAMEOVER:
            // Update Section
            if (IsKeyDown('R'))
            {
                board.reset();
                snake.reset(board.snakeInitPos());
                currentPage = GAME;
            }
            // -----------------------------------------

            // Draw Section
            BeginDrawing();
                ClearBackground(RAYWHITE);
                DrawText(gameoverText, gameoverTextPos, 154, 59, BLACK);
                DrawText(retryText, retryTextPos, 225, 23, BLACK);
                board.drawScore();
            EndDrawing();
            // ----------------------------------------
            break;

        default:
            std::cerr << "Invalid page" << std::endl;
            stop = false;
            break;
        }
        
    }

    CloseWindow();
    return 0;
}