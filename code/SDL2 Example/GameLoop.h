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

	void clean();

private:

	SDL_Window* window;
	SDL_Surface* screenSurface;
	SDL_Renderer* renderer;

	Player* player;
};

