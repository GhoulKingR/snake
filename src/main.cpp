#include <raylib.h>

#include "board.hpp"

Texture2D loadApple();

int main(void)
{
    constexpr int screenWidth = 800;
    constexpr int screenHeight = 450;
    InitWindow(screenWidth, screenHeight, "Snake Game");
    SetTargetFPS(60);

    // Object and Texture initializatons
    const Texture2D apple = loadApple();
    Board board(apple);
    // ---------------------------------------------

    while (!WindowShouldClose())
    {
        // Update Section

        // -----------------------------------------

        // Draw Section
        BeginDrawing();
            ClearBackground(RAYWHITE);
            board.draw();
        EndDrawing();
        // ----------------------------------------
    }
    
    UnloadTexture(apple);
    CloseWindow();
    return 0;
}

Texture2D loadApple()
{
    Image apple = LoadImage("assets/apple.png");
    ImageResize(&apple, 40, 40);
    Texture2D texture = LoadTextureFromImage(apple);
    UnloadImage(apple);
    return texture;
}