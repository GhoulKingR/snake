#include <raylib.h>
#include <raymath.h>
#include <iostream>
#include <string>
#include <ctime>
#include <cstdlib>

#include "board.hpp"

static constexpr int cellWidth = 20;  // 31
static constexpr int cellHeight = 20; // 20
static const Vector2 gridSize = { 31, 20 };

Board::Board()
{
    // select a random place within the grid boundaries to place the apple
    srand(time(NULL));
    applePos.x = rand() % (int) gridSize.x;
    applePos.y = rand() % (int) gridSize.y;
}

void Board::draw() const
{
    // playable area
    DrawRectangleLinesEx((Rectangle){13, 12, 648, 427}, 5, (Color){127, 127, 127, 255});
    DrawRectangle(18, 17, 638, 417, (Color){177, 199, 177, 255});

    // score section
    DrawRectangleLinesEx((Rectangle){672, 12, 115, 52}, 3, (Color){127, 127, 127, 255});
    DrawTexture(apple.get40(), 672, 19, WHITE);
    DrawText(std::to_string(score).c_str(), 716, 23, 32, BLACK);

    // apple
    Vector2 absoluteApple = gridPosToAbsolute(applePos);
    DrawTexture(apple.get20(), absoluteApple.x, absoluteApple.y, WHITE);
}

// Convert grid to absolute location
// grid is 31x20
const Vector2 Board::gridPosToAbsolute(const Vector2 gridPos) const
{
    Vector2 result;
    result.x = 18 + (gridPos.x * cellWidth);
    result.y = 17 + (gridPos.y * cellHeight);
    return result;
}

const Texture2D Apple::get20() const
{
    return apple20x20;
}
const Texture2D Apple::get40() const
{
    return apple40x40;
}

const Vector2 Board::snakeInitPos() const
{
    auto division = Vector2Divide(gridSize, (Vector2){2, 2});
    // have to convert to integer to prevent .5s from offsetting the grid position of the snake
    int x = (int) division.x;
    int y = (int) division.y;
    return (Vector2) { (float) x, (float) y };
}

void Board::checkCollision(Snake& snake)
{
    if (Vector2Equals(applePos, snake.getHead()))
    {
        snake.grow();
        score++;
        applePos.x = rand() % (int) gridSize.x;
        applePos.y = rand() % (int) gridSize.y;
    }
}