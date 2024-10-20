#pragma once

#include <SDL.h>
#include <SDL_image.h>
#include <iostream>


class Player
{
public:
	Player(SDL_Renderer* sdlRenderer);

	void init();
	void render();
	void update();
	void clean();

private:
	SDL_Renderer* renderer;
	SDL_Texture* texture;
};

