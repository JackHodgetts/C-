#pragma once

#include <SDL.h>
#include <iostream>
#include "Player.h"
#include "FontRenderer.h"
#include "TiledMap.h"
//#include "TextRenderer.h"

const int screenWeight = 1000;
const int screenHeight = 800;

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
	//TextRenderer* textRenderer;

	std::unique_ptr<FontRenderer> fontRenderer;
	std::unique_ptr<TiledMap> tiledMap;

	Player* player;
};

