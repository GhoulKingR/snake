#include "snake.hpp"

#include <raylib.h>
#include <raymath.h>

constexpr Vector2 DIR_UP = (Vector2){0, -1};
constexpr Vector2 DIR_DOWN = (Vector2){0, 1};
constexpr Vector2 DIR_RIGHT = (Vector2){1, 0};
constexpr Vector2 DIR_LEFT = (Vector2){-1, 0};

Snake::Snake(const Vector2 initPosition)
{
    loadTextures();
    reset(initPosition);
}

void Snake::reset(const Vector2 initPosition)
{
    Vector2 tail = Vector2Subtract(initPosition, DIR_RIGHT);
    body.clear();
    body.push_front(tail);
    body.push_front(initPosition);
    direction = DIR_RIGHT;
}

const Vector2& Snake::getHead() const
{
    return body[0];
}

void Snake::grow()
{
    expand = true;
}

void Snake::move()
{
    // listen for key presses to change the snake's direction
    if (IsKeyDown(KEY_UP) && !Vector2Equals(DIR_DOWN, direction))
        direction = DIR_UP;
    else if (IsKeyDown(KEY_LEFT) && !Vector2Equals(DIR_RIGHT, direction))
        direction = DIR_LEFT;
    else if (IsKeyDown(KEY_RIGHT) && !Vector2Equals(DIR_LEFT, direction))
        direction = DIR_RIGHT;
    else if (IsKeyDown(KEY_DOWN) && !Vector2Equals(DIR_UP, direction))
        direction = DIR_DOWN;

    body.push_front(Vector2Add(body[0], direction));
    
    if (expand)
        expand = false;
    else
        body.pop_back();
}

const bool Snake::checkSelfCollide() const
{
    const Vector2 head = body[0];
    const int len = body.size();
    for (int i = 1; i < len; i++) {
        if (Vector2Equals(head, body[i]))
            return true;
    }
    return false;
}

void Snake::draw(const Board &board) const
{
    // Get head texture to render based on direction
    Texture2D head;
    if (Vector2Equals(DIR_UP, direction))
        head = head_up;
    else if (Vector2Equals(DIR_DOWN, direction))
        head = head_down;
    else if (Vector2Equals(DIR_RIGHT, direction))
        head = head_right;
    else if (Vector2Equals(DIR_LEFT, direction))
        head = head_left;

    // render head
    const Vector2 renderHead = board.gridPosToAbsolute(body[0]);
    DrawTexture(head, renderHead.x, renderHead.y, WHITE);

    // render rest of body
    const int tail = body.size() - 1;
    for (int i = 1; i < tail; i++)
    {
        const Vector2 front = Vector2Subtract(body[i - 1], body[i]);
        const Vector2 back = Vector2Subtract(body[i + 1], body[i]);
        Texture2D bodyTexture;

        if ((Vector2Equals(DIR_UP, front) && Vector2Equals(DIR_DOWN, back)) || (Vector2Equals(DIR_DOWN, front) && Vector2Equals(DIR_UP, back)))
        {
            bodyTexture = body_vertical;
        }
        else if ((Vector2Equals(DIR_LEFT, front) && Vector2Equals(DIR_RIGHT, back)) || (Vector2Equals(DIR_RIGHT, front) && Vector2Equals(DIR_LEFT, back)))
        {
            bodyTexture = body_horizontal;
        }
        else if ((Vector2Equals(DIR_LEFT, front) && Vector2Equals(DIR_DOWN, back)) || (Vector2Equals(DIR_DOWN, front) && Vector2Equals(DIR_LEFT, back)))
        {
            bodyTexture = body_bottomleft;
        }
        else if ((Vector2Equals(DIR_UP, front) && Vector2Equals(DIR_RIGHT, back)) || (Vector2Equals(DIR_RIGHT, front) && Vector2Equals(DIR_UP, back)))
        {
            bodyTexture = body_topright;
        }
        else if ((Vector2Equals(DIR_LEFT, front) && Vector2Equals(DIR_UP, back)) || (Vector2Equals(DIR_UP, front) && Vector2Equals(DIR_LEFT, back)))
        {
            bodyTexture = body_topleft;
        }
        else if ((Vector2Equals(DIR_DOWN, front) && Vector2Equals(DIR_RIGHT, back)) || (Vector2Equals(DIR_RIGHT, front) && Vector2Equals(DIR_DOWN, back)))
        {
            bodyTexture = body_bottomright;
        }

        const Vector2 renderPos = board.gridPosToAbsolute(body[i]);
        DrawTexture(bodyTexture, renderPos.x, renderPos.y, WHITE);
    }

    // Get tail texture to render based on direction
    const Vector2 tailDirection = Vector2Subtract(body[tail - 1], body[tail]);
    Texture2D tailTexture;
    if (Vector2Equals(DIR_UP, tailDirection))
        tailTexture = tail_down;
    else if (Vector2Equals(DIR_DOWN, tailDirection))
        tailTexture = tail_up;
    else if (Vector2Equals(DIR_RIGHT, tailDirection))
        tailTexture = tail_left;
    else if (Vector2Equals(DIR_LEFT, tailDirection))
        tailTexture = tail_right;
    
    // render the tail
    const Vector2 renderTail = board.gridPosToAbsolute(body[tail]);
    DrawTexture(tailTexture, renderTail.x, renderTail.y, WHITE);
}

Snake::~Snake()
{
    // unload all textures
    UnloadTexture(body_bottomleft);
    UnloadTexture(body_bottomright);
    UnloadTexture(body_horizontal);
    UnloadTexture(body_topleft);
    UnloadTexture(body_topright);
    UnloadTexture(body_vertical);
    UnloadTexture(head_down);
    UnloadTexture(head_left);
    UnloadTexture(head_right);
    UnloadTexture(head_up);
    UnloadTexture(tail_down);
    UnloadTexture(tail_left);
    UnloadTexture(tail_right);
    UnloadTexture(tail_up);
}

void Snake::loadTextures()
{
    // load all the textures to memory
    Image b_bottomleft = LoadImage("assets/body_bottomleft.png");
    ImageResize(&b_bottomleft, 20, 20);
    body_bottomleft = LoadTextureFromImage(b_bottomleft);
    UnloadImage(b_bottomleft);

    Image b_bottomright = LoadImage("assets/body_bottomright.png");
    ImageResize(&b_bottomright, 20, 20);
    body_bottomright = LoadTextureFromImage(b_bottomright);
    UnloadImage(b_bottomright);

    Image b_horizontal = LoadImage("assets/body_horizontal.png");
    ImageResize(&b_horizontal, 20, 20);
    body_horizontal = LoadTextureFromImage(b_horizontal);
    UnloadImage(b_horizontal);

    Image b_topleft = LoadImage("assets/body_topleft.png");
    ImageResize(&b_topleft, 20, 20);
    body_topleft = LoadTextureFromImage(b_topleft);
    UnloadImage(b_topleft);

    Image b_topright = LoadImage("assets/body_topright.png");
    ImageResize(&b_topright, 20, 20);
    body_topright = LoadTextureFromImage(b_topright);
    UnloadImage(b_topright);

    Image b_vertical = LoadImage("assets/body_vertical.png");
    ImageResize(&b_vertical, 20, 20);
    body_vertical = LoadTextureFromImage(b_vertical);
    UnloadImage(b_vertical);

    Image h_down = LoadImage("assets/head_down.png");
    ImageResize(&h_down, 20, 20);
    head_down = LoadTextureFromImage(h_down);
    UnloadImage(h_down);

    Image h_left = LoadImage("assets/head_left.png");
    ImageResize(&h_left, 20, 20);
    head_left = LoadTextureFromImage(h_left);
    UnloadImage(h_left);

    Image h_right = LoadImage("assets/head_right.png");
    ImageResize(&h_right, 20, 20);
    head_right = LoadTextureFromImage(h_right);
    UnloadImage(h_right);

    Image h_up = LoadImage("assets/head_up.png");
    ImageResize(&h_up, 20, 20);
    head_up = LoadTextureFromImage(h_up);
    UnloadImage(h_up);

    Image t_down = LoadImage("assets/tail_down.png");
    ImageResize(&t_down, 20, 20);
    tail_down = LoadTextureFromImage(t_down);
    UnloadImage(t_down);

    Image t_left = LoadImage("assets/tail_left.png");
    ImageResize(&t_left, 20, 20);
    tail_left = LoadTextureFromImage(t_left);
    UnloadImage(t_left);

    Image t_right = LoadImage("assets/tail_right.png");
    ImageResize(&t_right, 20, 20);
    tail_right = LoadTextureFromImage(t_right);
    UnloadImage(t_right);

    Image t_up = LoadImage("assets/tail_up.png");
    ImageResize(&t_up, 20, 20);
    tail_up = LoadTextureFromImage(t_up);
    UnloadImage(t_up);
}