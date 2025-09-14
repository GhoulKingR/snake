#pragma once

#include <raylib.h>

class Board
{
    Texture2D apple;
    int score = 0;
public:
    Board(Texture2D apple): apple(apple) {}
    void draw();
};