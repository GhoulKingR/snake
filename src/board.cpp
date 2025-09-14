#include <raylib.h>
#include <iostream>
#include <string>

#include "board.hpp"

void Board::draw()
{
    // playable area
    DrawRectangleLinesEx((Rectangle) { 13, 12, 644, 425 }, 5, (Color) { 127, 127, 127, 255 });
    DrawRectangle(18, 17, 634, 415, (Color) { 177, 199, 177, 255 });
    
    // score
    DrawRectangleLinesEx((Rectangle) { 672, 12, 115, 52 }, 3, (Color) { 127, 127, 127, 255 });
    DrawTexture(apple, 672, 19, WHITE);
    DrawText(std::to_string(score).c_str(), 716, 23, 32, BLACK);
}