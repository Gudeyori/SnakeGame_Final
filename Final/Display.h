#pragma once
#include <string>
#include <raylib.h>
#include "GameManager.h"

class Display
{
public:
	static const int screenWidth = 800;
	static const int screenHeight = 800;

	void OpenGameWindow();
	void CloseGameWindow();

	void BeginFrame();
	void Draw(GameManager& game); // draws the game, or the pause / game over screen
	void EndFrame();

	void DisplayScreenText(std::string text1, std::string text2);
	void Pause();
	void GameOver();
};
