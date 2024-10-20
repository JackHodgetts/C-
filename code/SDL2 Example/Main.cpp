#include <iostream>
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include "GameLoop.h"


int main() 
{
	GameLoop gameLoop = GameLoop();

	if (gameLoop.init() < 0) 
	{
		return 1;
	}

	while (gameLoop.keepAlive()) {
		gameLoop.update();
		gameLoop.render();
	}

	gameLoop.clean();

	return 0;
}