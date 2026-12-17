#include "Fruit.h"

void Fruit::Spawn(std::vector<std::vector<Node>>& grid, Snake& snake)
{
	bool isOverlapping;

	do
	{
		isOverlapping = false;
		row = GetRandomValue(0, grid.size() - 1);
		col = GetRandomValue(0, grid[0].size() - 1);

		for (int i = 0; i < snake.player.size(); i++)
		{
			if (row == snake.player[i].row &&
				col == snake.player[i].col)
			{
				isOverlapping = true;
				break;
			}
		}

	} while (isOverlapping);
}

void Fruit::Draw(std::vector<std::vector<Node>>& grid)
{
	Node& node = grid[row][col];
	DrawRectangleV(node.position, Vector2{ node.size, node.size }, color);
}

bool Fruit::IsEaten(Snake& snake)
{
	return snake.player[0].row == row && snake.player[0].col == col;
}
