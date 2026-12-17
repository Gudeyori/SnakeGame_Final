#pragma once
#include <vector>
#include <raylib.h>
#include "Node.h"
#include "Snake.h"

class Fruit
{
public:
	int row = 0;
	int col = 0;
	Color color = YELLOW;

	void Spawn(std::vector<std::vector<Node>>& grid, Snake& snake);
	void Draw(std::vector<std::vector<Node>>& grid);

	bool IsEaten(Snake& snake);
};
