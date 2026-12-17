#include "Display.h"

void Display::OpenGameWindow()
{
	InitWindow(screenWidth, screenHeight, "Snake Game");
	SetTargetFPS(60);
}

void Display::CloseGameWindow()
{
	CloseWindow();
}

void Display::BeginFrame()
{
	BeginDrawing();
	ClearBackground(BLACK);
}

void Display::Draw(GameManager& game)
{
	if (game.gameOver)
	{
		GameOver();
	}
	else if (game.isPaused)
	{
		Pause();
	}
	else
	{
		// draw the heat first so the snake shows on top
		for (int i = 0; i < game.grid.size(); i++)
			for (int j = 0; j < game.grid[i].size(); j++)
				game.grid[i][j].DrawHeat();

		game.snake.Draw(game.grid);

		game.fruit.Draw(game.grid);

		if (game.hasPowerUp)
		{
			game.powerUp.Draw(game.grid);
		}

		// go through the entire grid and draw each node
		for (int i = 0; i < game.grid.size(); i++)
			for (int j = 0; j < game.grid[i].size(); j++)
				game.grid[i][j].Draw();

		if (IsKeyDown(KEY_C))
		{
			DrawPathLine(game);
		}
	}

	DrawBar(game);
}

void Display::EndFrame()
{
	EndDrawing();
}

void Display::DrawPathLine(GameManager& game)
{
	Snake::Piece& head = game.snake.player[0];
	Node* previous = &game.grid[head.row][head.col];

	for (Node* node : game.pathfinding.aStarTracedPath)
	{
		float half = node->size / 2;

		Vector2 s = Vector2{ previous->position.x + half, previous->position.y + half };
		Vector2 e = Vector2{ node->position.x + half, node->position.y + half };

		DrawLineEx(s, e, 3, DARKPURPLE);
		previous = node;
	}
}

void Display::DrawBar(GameManager& game)
{
	int fontSize = 20;
	int boxSize = 30;
	int boxY = (GameManager::barHeight - boxSize) / 2;
	int textY = (GameManager::barHeight - fontSize) / 2;

	DrawText("COST", 15, textY, fontSize, WHITE);

	// one box for each cost, drawn the same way as the grid
	for (int cost = 1; cost <= 5; cost++)
	{
		float boxX = 85 + (cost - 1) * (boxSize + 8);

		Node box = Node(0, 0, Vector2{ boxX, (float)boxY }, boxSize);
		box.weight = cost;
		box.DrawHeat();
		box.Draw();

		std::string number = std::to_string(cost);
		int numberWidth = MeasureText(number.c_str(), fontSize);
		DrawText(number.c_str(), boxX + boxSize / 2 - numberWidth / 2, textY, fontSize, WHITE);
	}

	if (IsKeyDown(KEY_C) && !game.gameOver && !game.isPaused)
	{
		std::string pathText = "NO PATH";

		if (!game.pathfinding.aStarTracedPath.empty())
		{
			pathText = "PATH COST: " + std::to_string(game.pathfinding.GetPathCost());
		}

		DrawText(pathText.c_str(), 300, textY, fontSize, RED);
	}

	std::string scoreText = "SCORE: " + std::to_string(game.fruitCount);
	DrawText(scoreText.c_str(), 510, textY, fontSize, WHITE);

	if (game.movementOverride)
	{
		// TextFormat shows the time with 1 decimal
		DrawText(TextFormat("AI %.1f", game.movementOverrideTimeLeft), 680, textY, fontSize, SKYBLUE);
	}
	else
	{
		DrawText("HUMAN", 680, textY, fontSize, WHITE);
	}
}

void Display::DisplayScreenText(std::string text1, std::string text2)
{
	std::string text = text1;
	std::string subText = text2;

	int fontSize = 76;
	int subFontSize = fontSize / 2;

	int textWidth = MeasureText(text.c_str(), fontSize);
	int halfTextWidth = textWidth / 2;

	int subTextWidth = MeasureText(subText.c_str(), subFontSize);
	int halfSubTextWidth = subTextWidth / 2;

	int halfWidth = screenWidth / 2;
	int halfHeight = screenHeight / 2;
	int halfFontSize = fontSize / 2;

	int padding = halfFontSize + 20;

	DrawText(text.c_str(), halfWidth - halfTextWidth, halfHeight - halfFontSize, fontSize, WHITE);
	DrawText(subText.c_str(), halfWidth - halfSubTextWidth, halfHeight + padding, subFontSize, GRAY);
}

void Display::Pause()
{
	DisplayScreenText("PAUSE!", "PRESS 'P' TO CONTINUE");
}

void Display::GameOver()
{
	DisplayScreenText("GAME OVER!", "PRESS 'R' TO RESTART");
}
