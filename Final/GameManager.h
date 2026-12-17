#pragma once
#include <vector>
#include "Node.h"
#include "Snake.h"
#include "Fruit.h"
#include "Pathfinding.h"

class GameManager
{
public:
	static const int barHeight = 60; // the bar above the grid

	// these change with the grid presets
	int rows = 10;
	int cols = 10;
	int nodeSize = 80;
	int minHotZones = 1;
	int maxHotZones = 2;

	std::vector<std::vector<Node>> grid; // 2D vector of Nodes

	Snake snake;

	Fruit fruit;
	int fruitCount = 0;

	// the blue fruit, eating it lets the AI steer
	Fruit powerUp;
	bool hasPowerUp = false;
	int fruitsUntilPowerUp = 5;

	bool movementOverride = false; // true while the AI is steering
	float movementOverrideTimeLeft = 0; // in seconds

	Pathfinding pathfinding;

	int frameCount = 0;

	bool isPaused = false;
	bool gameOver = false;

	void Start(); // where starting stuff goes
	void HandleInput();
	void Update(); // frame by frame calculation

	void CreateGrid();
	void CreateHotZones(int numberOfHotZones);
	void ResetNodes(); // set visitied to false to allow new paths to be drawn
	void ChangeGridSize(int newRows, int newCols, int newNodeSize, int newMinHotZones, int newMaxHotZones);
	void SpawnFruit();
	void SpawnPowerUp();
	void CheckFruit();
	bool HasFreeCell(int fruitsOnGrid); // is there room for another fruit?
	void FindPathToFruit(); // whichever fruit is cheapest to reach
	void SteerSnake(); // the AI picks the next direction
	bool IsSafe(int row, int col);
	void Restart();
};
