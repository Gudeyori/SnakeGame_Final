#pragma once
#include <vector>
#include <raylib.h>
#include "Node.h"

class Snake
{
public:

	struct Piece
	{
		int row = 0;
		int col = 0;
		Color color = WHITE;

		void Draw(std::vector<std::vector<Node>>& grid)
		{
			Node& node = grid[row][col];
			DrawRectangleV(node.position, Vector2{ node.size, node.size }, color);
		}
	};

	std::vector<Piece> player;

	// how many rows and cols the head moves each step
	int rowSpeed = 1;
	int colSpeed = 0;

	// only one turn is allowed per move, so the snake cant reverse into itself
	bool hasTurned = false;

	void HandleInput();
	void Move();
	void Grow();
	void Draw(std::vector<std::vector<Node>>& grid);
	void Restart(std::vector<std::vector<Node>>& grid);

	bool OutOfBounds(std::vector<std::vector<Node>>& grid);
	bool HitsBody();
};
