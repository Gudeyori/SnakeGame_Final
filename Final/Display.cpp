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
		game.snake.Draw(game.grid);

		game.fruit.Draw(game.grid);

		// go through the entire grid and draw each node
		for (int i = 0; i < game.grid.size(); i++)
			for (int j = 0; j < game.grid[i].size(); j++)
				game.grid[i][j].Draw();
	}
}

void Display::EndFrame()
{
	EndDrawing();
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
