#pragma once

#include <SDL.h>
#include <iostream>
#include "Player.h"

const int screenWeight = 800;
const int screenHeight = 600;

class GameLoop
{
public:
	int init();

	bool keepAlive();

	void update();

	void render();

	void handleInput(SDL_Scancode& keyScanCode);

	void clean();

	SDL_Renderer* getRenderer() 
	{
		return renderer;
	}

private:

	SDL_Window* window;
	SDL_Surface* screenSurface;
	SDL_Renderer* renderer;

	Player* player;
};

