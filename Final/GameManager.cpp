#include "GameManager.h"
#include <ctime>
#include <queue>
#include <algorithm>

void GameManager::Start()
{
	// MAKE SURE STARTING FRUIT SPAWN ISNT ALWAYS THE SAME
	SetRandomSeed(time(NULL));

	powerUp.color = SKYBLUE;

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

	int framesPerMove = 20;

	if (movementOverride)
	{
		framesPerMove = 10; // the AI moves twice as fast
		movementOverrideTimeLeft -= GetFrameTime();

		if (movementOverrideTimeLeft <= 0)
		{
			movementOverride = false;
			framesPerMove = 20;
		}
	}

	if (!movementOverride)
	{
		snake.HandleInput();
	}

	if (frameCount % framesPerMove != 0)
		return;

	if (movementOverride)
	{
		// find a new path right before every move, then only take its first step
		FindPathToFruit();
		SteerSnake();
	}

	snake.Move();

	// check if the head collides with a border or its own body
	if (snake.OutOfBounds(grid) || snake.HitsBody())
	{
		gameOver = true;
		return;
	}

	CheckFruit();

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

void GameManager::SpawnFruit()
{
	// dont spawn on top of the power up
	do
	{
		fruit.Spawn(grid, snake);
	} while (hasPowerUp && fruit.row == powerUp.row && fruit.col == powerUp.col);
}

void GameManager::SpawnPowerUp()
{
	// dont spawn on top of the fruit
	do
	{
		powerUp.Spawn(grid, snake);
	} while (powerUp.row == fruit.row && powerUp.col == fruit.col);

	hasPowerUp = true;
}

void GameManager::CheckFruit()
{
	if (fruit.IsEaten(snake)) // ran into a fruit
	{
		fruitCount++;
		snake.Grow();

		// no room left for another fruit, so the game is over
		if (!HasFreeCell(hasPowerUp ? 1 : 0))
		{
			gameOver = true;
			return;
		}

		SpawnFruit();

		// every 5 fruits a power up appears, but only one at a time
		if (!hasPowerUp)
		{
			fruitsUntilPowerUp--;

			if (fruitsUntilPowerUp <= 0 && HasFreeCell(1))
			{
				SpawnPowerUp();
				fruitsUntilPowerUp = 5;
			}
		}
	}
	else if (hasPowerUp && powerUp.IsEaten(snake)) // ran into a power up
	{
		fruitCount++;
		snake.Grow();
		hasPowerUp = false;

		// the AI takes over, or gets its 10 seconds back
		movementOverride = true;
		movementOverrideTimeLeft = 10;
	}
}

bool GameManager::HasFreeCell(int fruitsOnGrid)
{
	// the snake just grew, so its last 2 pieces share a cell
	int takenCells = snake.player.size() - 1 + fruitsOnGrid;

	return takenCells < rows * cols;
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

	if (hasPowerUp)
	{
		std::vector<Node*> fruitPath = pathfinding.aStarTracedPath;
		int fruitPathCost = pathfinding.GetPathCost();

		pathfinding.AStar(grid, start, &grid[powerUp.row][powerUp.col]);

		// keep the fruits path if its cheaper, or if the power up cant be reached
		if (pathfinding.aStarTracedPath.empty() ||
			(!fruitPath.empty() && fruitPathCost <= pathfinding.GetPathCost()))
		{
			pathfinding.aStarTracedPath = fruitPath;
		}
	}

	// unblock the body, because the snake is about to move
	for (int i = 1; i < snake.player.size(); i++)
	{
		grid[snake.player[i].row][snake.player[i].col].blocked = false;
	}
}

void GameManager::SteerSnake()
{
	int headRow = snake.player[0].row;
	int headCol = snake.player[0].col;

	// follow the path
	if (!pathfinding.aStarTracedPath.empty())
	{
		Node* next = pathfinding.aStarTracedPath[0];
		snake.rowSpeed = next->row - headRow;
		snake.colSpeed = next->col - headCol;
		return;
	}

	// no path, so keep going straight if its safe
	if (IsSafe(headRow + snake.rowSpeed, headCol + snake.colSpeed))
		return;

	// otherwise turn to any side that is safe
	int rowSpeeds[4] = { -1, 1, 0, 0 };
	int colSpeeds[4] = { 0, 0, -1, 1 };

	for (int i = 0; i < 4; i++)
	{
		if (IsSafe(headRow + rowSpeeds[i], headCol + colSpeeds[i]))
		{
			snake.rowSpeed = rowSpeeds[i];
			snake.colSpeed = colSpeeds[i];
			return;
		}
	}
}

bool GameManager::IsSafe(int row, int col)
{
	if (row < 0 || col < 0 || row >= rows || col >= cols)
		return false;

	// the last piece is skipped because it moves out of the way
	for (int i = 0; i < (int)snake.player.size() - 1; i++)
	{
		if (row == snake.player[i].row && col == snake.player[i].col)
			return false;
	}

	return true;
}

void GameManager::Restart()
{
	CreateGrid();
	CreateHotZones(GetRandomValue(minHotZones, maxHotZones));

	snake.Restart(grid);

	frameCount = 0;
	fruitCount = 0;

	hasPowerUp = false;
	fruitsUntilPowerUp = 5;
	movementOverride = false;
	movementOverrideTimeLeft = 0;

	SpawnFruit();
	FindPathToFruit();

	isPaused = false;
	gameOver = false;
}
