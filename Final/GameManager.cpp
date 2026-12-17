#include "GameManager.h"
#include <ctime>

void GameManager::Start()
{
	// MAKE SURE STARTING FRUIT SPAWN ISNT ALWAYS THE SAME
	SetRandomSeed(time(NULL));

	CreateGrid();
	Restart();
}

void GameManager::HandleInput()
{
	if (!gameOver && IsKeyPressed(KEY_P))
	{
		isPaused = !isPaused;
	}

	if (IsKeyPressed(KEY_R))
	{
		Restart();
	}

	// grid size presets
	if (IsKeyPressed(KEY_ONE))
	{
		ChangeGridSize(10, 10, 80);
	}

	if (IsKeyPressed(KEY_TWO))
	{
		ChangeGridSize(20, 20, 40);
	}

	if (IsKeyPressed(KEY_THREE))
	{
		ChangeGridSize(32, 32, 25);
	}
}

void GameManager::Update()
{
	if (gameOver || isPaused)
		return;

	frameCount++;

	snake.HandleInput();

	if (frameCount % 20 != 0)
		return;

	snake.Move();

	// check if the head collides with a border or its own body
	if (snake.OutOfBounds(grid) || snake.HitsBody())
	{
		gameOver = true;
		return;
	}

	if (fruit.IsEaten(snake)) // ran into a fruit
	{
		fruitCount++;
		snake.Grow();
		fruit.Spawn(grid, snake);
	}
}

void GameManager::CreateGrid()
{
	// clear grid! :D
	grid.clear();

	// populate the grid
	for (int row = 0; row < rows; row++)
	{
		std::vector<Node> rowNodes;
		float y = nodeSize * row;
		for (int col = 0; col < cols; col++)
		{
			float x = nodeSize * col;
			Node node = Node(row, col, { x, y }, nodeSize);
			rowNodes.push_back(node);
		}
		grid.push_back(rowNodes);
	}
}

void GameManager::ChangeGridSize(int newRows, int newCols, int newNodeSize)
{
	rows = newRows;
	cols = newCols;
	nodeSize = newNodeSize;

	CreateGrid();
	Restart();
}

void GameManager::Restart()
{
	snake.Restart(grid);

	frameCount = 0;
	fruitCount = 0;

	fruit.Spawn(grid, snake);

	isPaused = false;
	gameOver = false;
}
