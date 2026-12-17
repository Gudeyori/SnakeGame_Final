#pragma once
#include <string>
#include <raylib.h>
#include "GameManager.h"

class Display
{
public:
	static const int screenWidth = 800;
	static const int screenHeight = 800 + GameManager::barHeight;

	void OpenGameWindow();
	void CloseGameWindow();

	void BeginFrame();
	void Draw(GameManager& game); // draws the game, or the pause / game over screen
	void EndFrame();

	void DrawPathLine(GameManager& game); // from the head to the fruit
	void DrawBar(GameManager& game); // cost legend, path cost, score and mode

	void DisplayScreenText(std::string text1, std::string text2);
	void Pause();
	void GameOver();
};
