#include "GameManager.h"
#include "Display.h"

int main()
{
	GameManager game;
	Display display;

	game.Start();
	display.OpenGameWindow();

	while (!WindowShouldClose())
	{
		game.HandleInput();
		game.Update();

		display.BeginFrame();
		display.Draw(game);
		display.EndFrame();
	}

	display.CloseGameWindow();

	return 0;
}
