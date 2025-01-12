#pragma once

#include <SDL.h>
#include <SDL_image.h>
#include <iostream>
#include <cmath>
#include "Enemy.h" 
#include "EnemyManager.h"


class EnemyManager;

class Player
{
public:
	
	Player(SDL_Renderer* sdlRenderer, EnemyManager* enemyManager);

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

	void setPosition(int newX, int newY) {
		x = newX;
		y = newY;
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
	EnemyManager* enemyManager;
};

