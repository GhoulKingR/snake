#pragma once

#include <deque>
#include <raylib.h>

#include "board.hpp"

class Board;
class Snake
{
private:
    void loadTextures();

    Texture2D body_bottomleft;
    Texture2D body_bottomright;
    Texture2D body_horizontal;
    Texture2D body_topleft;
    Texture2D body_topright;
    Texture2D body_vertical;
    Texture2D head_down;
    Texture2D head_left;
    Texture2D head_right;
    Texture2D head_up;
    Texture2D tail_down;
    Texture2D tail_left;
    Texture2D tail_right;
    Texture2D tail_up;

    std::deque<Vector2> body;
    bool expand = false;
    Vector2 direction;

public:
    Snake(const Vector2 initPosition);
    ~Snake();
    void draw(const Board& board) const;
    const Vector2& getHead() const;
    void move();
    void grow();
    void reset(const Vector2 initPosition);
    const bool checkSelfCollide() const;
};
