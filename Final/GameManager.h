#pragma once
#include <vector>
#include "Node.h"
#include "Snake.h"
#include "Fruit.h"

class GameManager
{
public:
	// these change with the grid presets
	int rows = 10;
	int cols = 10;
	int nodeSize = 80;

	std::vector<std::vector<Node>> grid; // 2D vector of Nodes

	Snake snake;

	Fruit fruit;
	int fruitCount = 0;

	int frameCount = 0;

	bool isPaused = false;
	bool gameOver = false;

	void Start(); // where starting stuff goes
	void HandleInput();
	void Update(); // frame by frame calculation

	void CreateGrid();
	void ChangeGridSize(int newRows, int newCols, int newNodeSize);
	void Restart();
};
