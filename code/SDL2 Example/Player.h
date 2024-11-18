#pragma once

#include <SDL.h>
#include <SDL_image.h>
#include <iostream>
#include <cmath>


class Player
{
public:
	
	Player(SDL_Renderer* sdlRenderer);


	void init();
	void render();
	void update();
	void clean();

	void moveForward();

	void moveBackward();

	void rotateRight();
		
	void rotateLeft();

	float getAngle() 
	{
		return angle;
	}

	float getX() const { return x; }
	float getY() const { return y; }

	/*int getWidth() const
	{
		return portion.w;
	}

	int getHeight() const
	{
		return portion.h;
	}*/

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

