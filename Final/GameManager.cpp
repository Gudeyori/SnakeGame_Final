#include "GameManager.h"
#include <ctime>
#include <queue>
#include <algorithm>

void GameManager::Start()
{
	// MAKE SURE STARTING FRUIT SPAWN ISNT ALWAYS THE SAME
	SetRandomSeed(time(NULL));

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
		ChangeGridSize(10, 10, 80, 1, 2);
	}

	if (IsKeyPressed(KEY_TWO))
	{
		ChangeGridSize(20, 20, 40, 3, 5);
	}

	if (IsKeyPressed(KEY_THREE))
	{
		ChangeGridSize(32, 32, 25, 3, 7);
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

	// the snake moved, so the old path is out of date
	FindPathToFruit();
}

void GameManager::CreateGrid()
{
	// clear grid! :D
	grid.clear();

	// populate the grid
	for (int row = 0; row < rows; row++)
	{
		std::vector<Node> rowNodes;
		float y = barHeight + nodeSize * row;
		for (int col = 0; col < cols; col++)
		{
			float x = nodeSize * col;
			Node node = Node(row, col, { x, y }, nodeSize);
			rowNodes.push_back(node);
		}
		grid.push_back(rowNodes);
	}
}

void GameManager::CreateHotZones(int numberOfHotZones)
{
	for (int i = 0; i < numberOfHotZones; i++)
	{
		int range = 4; // how far out hotspot goes, 4 makes the center cost 5
		int peakRow;
		int peakColumn;

		// only a center costs 5, so pick again if another hotzone is already centered here
		do
		{
			peakRow = GetRandomValue(0, (rows - 1));
			peakColumn = GetRandomValue(0, (cols - 1));
		} while (grid[peakRow][peakColumn].weight == 5);

		Node* peak = &grid[peakRow][peakColumn]; // put the center here

		ResetNodes(); // clean visited and step for this zone, allows overlaping zones

		// reminder to self again
		// queue is first in first out
		std::queue<Node*> toHeat;
		toHeat.push(peak);
		peak->visited = true;
		peak->step = 0; // distance from center (0 because peak IS the center)

		while (!toHeat.empty())
		{
			Node* current = toHeat.front();
			toHeat.pop();

			float heat = range + 1 - current->step;

			// same as
			// if (heat > current->weight) current->weight = heat;
			current->weight = std::max(current->weight, heat);

			if (current->step == range)
				continue;

			for (Node* neighbor : pathfinding.GetNeighbors(grid, current))
			{
				if (neighbor->visited)
					continue;

				neighbor->visited = true;
				neighbor->step = current->step + 1;
				toHeat.push(neighbor);
			}
		}
	}

	ResetNodes();
}

void GameManager::ResetNodes()
{
	// reset each node to visited = false
	for (int row = 0; row < rows; row++)
	{
		for (int col = 0; col < cols; col++)
		{
			grid[row][col].Reset();
		}
	}
}

void GameManager::ChangeGridSize(int newRows, int newCols, int newNodeSize, int newMinHotZones, int newMaxHotZones)
{
	rows = newRows;
	cols = newCols;
	nodeSize = newNodeSize;
	minHotZones = newMinHotZones;
	maxHotZones = newMaxHotZones;

	Restart();
}

void GameManager::FindPathToFruit()
{
	// the snakes body is an obstacle
	// i starts at 1 because head is index 0!
	for (int i = 1; i < snake.player.size(); i++)
	{
		grid[snake.player[i].row][snake.player[i].col].blocked = true;
	}

	Node* start = &grid[snake.player[0].row][snake.player[0].col];
	Node* end = &grid[fruit.row][fruit.col];

	pathfinding.AStar(grid, start, end);

	// unblock the body, because the snake is about to move
	for (int i = 1; i < snake.player.size(); i++)
	{
		grid[snake.player[i].row][snake.player[i].col].blocked = false;
	}
}

void GameManager::Restart()
{
	CreateGrid();
	CreateHotZones(GetRandomValue(minHotZones, maxHotZones));

	snake.Restart(grid);

	frameCount = 0;
	fruitCount = 0;

	fruit.Spawn(grid, snake);
	FindPathToFruit();

	isPaused = false;
	gameOver = false;
}
