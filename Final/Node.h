
#pragma once
#include "raylib.h"
#include <string>
#include <float.h>

struct Node
{
    int row, col;
    Vector2 position;
    float size; // NODE_SIZE x NODE_SIZE

    Color outlineColor = GRAY;
    Color fillColor = DARKGRAY;

    bool blocked = false;
    bool startEnd = false;

    Node* parent = nullptr;
    int step = -1;

    float gCost = FLT_MAX; // total cost so far
    float hCost = FLT_MAX; // heuristic -> manhattan distance check
    float fCost = FLT_MAX; // final cost -> total cost

    float weight = 1;

    bool visited = false;

    std::string text = "";

    Node(int r, int c, Vector2 pos, float s);

    void DrawHeat();
    void DrawPath();
    void Draw();

    void Reset();

    bool atTheSameSpot(const Node& other) const;
};