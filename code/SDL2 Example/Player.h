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

	void moveForward() 
{
		x += moveSpeed;
	}

	void moveBackward() 
	{
		x -= moveSpeed;
	}

	void rotateRight() 
	{
		angle += 0.1f;
	}

	void rotateLeft() 
	{
		angle -= 0.1f;
	}

	float getAngle() 
	{
		return;
	}

private:

	int x = 0;
	int y = 0;
	int moveSpeed = 10;

	float angle = 0.0f;

	int windowWidth = 0;
	int windowHeight = 0;

	SDL_Rect portion;
	SDL_Renderer* renderer;
	SDL_Texture* texture;
};

