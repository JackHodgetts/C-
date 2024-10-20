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

	void moveRight() 
{
		x += moveSpeed;
	}

	void moveLeft() 
	{
		x -= moveSpeed;
	}

private:

	int x = 0;
	int y = 0;
	int moveSpeed = 10;

	int windowWidth = 0;
	int windowHeight = 0;

	SDL_Rect portion;
	SDL_Renderer* renderer;
	SDL_Texture* texture;
};

