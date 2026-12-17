#pragma once
#include <vector>
#include "Node.h"

class Pathfinding
{
public:
	std::vector<Node*> aStarTracedPath; // the path that A* found

	std::vector<Node*> GetNeighbors(std::vector<std::vector<Node>>& grid, Node* node);

	void AStar(std::vector<std::vector<Node>>& grid, Node* start, Node* end);

	int GetPathCost(); // total cost of every node the path enters
};
