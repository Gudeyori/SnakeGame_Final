#include "Pathfinding.h"
#include <queue>
#include <algorithm>
#include <iostream>

std::vector<Node*> Pathfinding::GetNeighbors(std::vector<std::vector<Node>>& grid, Node* node)
{
	std::vector<Node*> neightbors;

	auto isWithinGrid = [&](int row, int col) -> bool
		{
			return row >= 0 &&
				col >= 0 &&
				row < grid.size() &&
				col < grid[0].size();
		};

	if (isWithinGrid(node->row - 1, node->col))
		neightbors.push_back(&grid[node->row - 1][node->col]);

	if (isWithinGrid(node->row + 1, node->col))
		neightbors.push_back(&grid[node->row + 1][node->col]);

	if (isWithinGrid(node->row, node->col - 1))
		neightbors.push_back(&grid[node->row][node->col - 1]);

	if (isWithinGrid(node->row, node->col + 1))
		neightbors.push_back(&grid[node->row][node->col + 1]);

	return neightbors;
}

void Pathfinding::AStar(std::vector<std::vector<Node>>& grid, Node* start, Node* end)
{
	aStarTracedPath.clear();

	for (auto& row : grid)
		for (auto& node : row)
			node.Reset();

	auto Compare = [](Node* a, Node* b)
		{
			return a->fCost > b->fCost;
		};

	std::priority_queue<Node*, std::vector<Node*>, decltype(Compare)> openSet(Compare);

	openSet.push(start);
	start->gCost = 0;
	start->hCost = abs(start->row - end->row) + abs(start->col - end->col);
	start->fCost = start->gCost + start->hCost;

	while (!openSet.empty())
	{
		Node* current = openSet.top();
		openSet.pop();

		if (current->atTheSameSpot(*end))
		{
			while (current != start)
			{
				aStarTracedPath.push_back(current);
				current = current->parent;
			}

			std::reverse(aStarTracedPath.begin(), aStarTracedPath.end());
			return;
		}

		for (Node* neighbor : GetNeighbors(grid, current))
		{
			if (neighbor->blocked)
				continue;

			float tentativeCost = current->gCost + neighbor->weight;

			if (tentativeCost < neighbor->gCost)
			{
				neighbor->gCost = tentativeCost;
				neighbor->hCost = abs(neighbor->row - end->row) + abs(neighbor->col - end->col); //abs is absolute value
				neighbor->fCost = neighbor->gCost + neighbor->hCost;
				neighbor->parent = current;
				neighbor->step = current->step + 1;
				openSet.push(neighbor);
			}
		}
	}

	std::cout << "No viable path for A*" << std::endl;
}

int Pathfinding::GetPathCost()
{
	int cost = 0;

	for (Node* node : aStarTracedPath)
	{
		cost += node->weight;
	}

	return cost;
}
