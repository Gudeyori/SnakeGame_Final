#include "Node.h"

// row, col, position, size
Node::Node(int r, int c, Vector2 pos, float s)
{
    row = r;
    col = c;
    position = pos;
    size = s;
}

void Node::DrawHeat()
{
    if (weight <= 1)
        return;

    float strength = weight / 5.0f; // 5 is the "hottest" we can be
    DrawRectangle(position.x, position.y, size, size, Fade(YELLOW, strength)); // Fade makes colors see-through! :D
}

void Node::DrawPath()
{
    DrawRectangle(position.x, position.y, size, size, fillColor);
}

void Node::Draw()
{
    DrawRectangleLines(position.x, position.y, size, size, outlineColor);

    int textHeight = 20; // font Size -> text height
    int textWidth = MeasureText(text.c_str(), textHeight); // text width

    DrawText(text.c_str(),
        position.x + size / 2 - textWidth / 2,
        position.y + size / 2 - textHeight / 2,
        textHeight,
        BLACK);
}

void Node::Reset()
{
    gCost = FLT_MAX;
    hCost = FLT_MAX;
    fCost = FLT_MAX;
    step = -1;
    parent = nullptr;
    visited = false;

    if(!startEnd)
    text = "";
}

bool Node::atTheSameSpot(const Node& other) const
{
    return this->row == other.row && this->col == other.col;
}
