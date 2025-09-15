#pragma once

#include "snake.hpp"

#include <raylib.h>

class Snake;
class Apple
{
private:
    Texture2D apple40x40;
    Texture2D apple20x20;

public:
    Apple()
    {
        Image apple = LoadImage("assets/apple.png");

        ImageResize(&apple, 40, 40);
        apple40x40 = LoadTextureFromImage(apple);
        ImageResize(&apple, 20, 20);
        apple20x20 = LoadTextureFromImage(apple);

        UnloadImage(apple);
    }

    ~Apple()
    {
        UnloadTexture(apple40x40);
        UnloadTexture(apple20x20);
    }

    const Texture2D get20() const;
    const Texture2D get40() const;
};

class Board
{
private:
    int score = 0;
    Apple apple;
    Vector2 applePos;

public:
    Board();
    void draw() const;
    void checkCollision(Snake& snake);
    const Vector2 gridSize = {31, 20};
    const Vector2 gridPosToAbsolute(const Vector2) const;
    const Vector2 snakeInitPos() const;
};