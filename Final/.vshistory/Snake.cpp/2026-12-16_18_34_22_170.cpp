#include "Snake.h"

void Snake::HandleInput()
{
	if (hasTurned)
		return;

	if (IsKeyPressed(KEY_DOWN) && rowSpeed == 0)
	{
		rowSpeed = 1;
		colSpeed = 0;
		hasTurned = true;
	}
	else if (IsKeyPressed(KEY_UP) && rowSpeed == 0)
	{
		rowSpeed = -1;
		colSpeed = 0;
		hasTurned = true;
	}
	else if (IsKeyPressed(KEY_RIGHT) && colSpeed == 0)
	{
		rowSpeed = 0;
		colSpeed = 1;
		hasTurned = true;
	}
	else if (IsKeyPressed(KEY_LEFT) && colSpeed == 0)
	{
		rowSpeed = 0;
		colSpeed = -1;
		hasTurned = true;
	}
}

void Snake::Move()
{
	// move tail pieces to next spot in line
	for (int i = player.size() - 1; i > 0; i--)
	{
		player[i].row = player[i - 1].row;
		player[i].col = player[i - 1].col;
	}

	// move the head
	player[0].row += rowSpeed;
	player[0].col += colSpeed;

	hasTurned = false;
}

void Snake::Grow()
{
	Piece tail;
	tail.color = PURPLE;
	tail.row = player[player.size() - 1].row;
	tail.col = player[player.size() - 1].col;
	player.push_back(tail);
}

void Snake::Draw(std::vector<std::vector<Node>>& grid)
{
	for (Piece p : player)
	{
		p.Draw(grid);
	}
}

void Snake::Restart(std::vector<std::vector<Node>>& grid)
{
	player.clear();

	Piece head;
	head.color = DARKPURPLE;
	head.row = GetRandomValue(0, grid.size() - 1);
	head.col = GetRandomValue(0, grid[0].size() - 1);

	player.push_back(head);

	rowSpeed = 1;
	colSpeed = 0;
	hasTurned = false;
}

bool Snake::OutOfBounds(std::vector<std::vector<Node>>& grid)
{
	int rows = grid.size();
	int cols = grid[0].size();

	if (player[0].row < 0 || player[0].col < 0
		|| player[0].row >= rows || player[0].col >= cols)
	{
		return true;
	}
	else
	{
		return false;
	}
}

bool Snake::HitsBody()
{
	// check if the head hits its own body
	// i starts at 1 because head is index 0!
	for (int i = 1; i < player.size(); i++)
	{
		if (player[0].row == player[i].row &&
			player[0].col == player[i].col)
		{
			// dont need to keep checking pieces if game is already over
			return true;
		}
	}

	return false;
}
