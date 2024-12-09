#pragma once

#include <SDL.h>
#include <SDL_image.h>

#include <vector>
#include <math.h>
#include <algorithm>

#include "Player.h"
#include "TiledMap.h"

#define PI 3.141592265

using namespace std;

struct Bullet 
{
	float x, y, rotation, distance;
};

class BulletManager
{
public:

	int currentShot = 0;

	BulletManager(SDL_Renderer * renderer, Player * player) : renderer(renderer), player(player){}

	void init() 
	{
		SDL_Surface* surface = IMG_Load("assets/bullet2.png");
		this->bulletTexture = SDL_CreateTextureFromSurface(this->renderer, surface);
		SDL_FreeSurface(surface);
	}

	void update() 
	{
		for (auto& b : bullets) 
		{
			b.x += cos(b.rotation) * BULLET_VELOCITY;
			b.y -= sin(-b.rotation) * BULLET_VELOCITY;
			b.distance += BULLET_VELOCITY;

			// Create an SDL_Rect for the bullet
			SDL_Rect bulletRect = { (int)b.x, (int)b.y, 13, 13 };

			// Check for collision
			if (checkBulletCollision(bulletRect))
			{
				// Remove bullet if collision occurs
				b.distance = 751; // Mark for removal

			}

		}

		auto remove = std::remove_if(bullets.begin(), bullets.end(), [this](const Bullet& b) 
		{
			if (b.distance > 750) {
				if (currentShot > 0) 
				{
					currentShot--;
				}
				return true;
			}
			return false;
		});
		bullets.erase(remove, bullets.end());
	
	}

	void processInput() 
	{
		if (SDL_GetTicks() - lastShot > SHOOT_TIMER_MS && currentShot < maxShots) 
		{
			bullets.push_back(Bullet{ (float) player->getX() + 36 + (36 * cos(player->getAngle())), (float)player->getY() + 19 - (19 * sin(-player->getAngle())), player->getAngle(), 0.0f});
			lastShot = SDL_GetTicks();
			std::cout << "Bullet fire at" << lastShot << " ms\n";
			currentShot++;
		}		
	}

	void draw() 
	{
		SDL_Point center = { 5, 5 };
		for (auto& b : bullets) {
			SDL_Rect dest = { b.x, b.y, 13, 13 };
			SDL_RenderCopyEx(renderer, bulletTexture, 0, &dest, b.rotation, &center, SDL_FLIP_NONE);
		}
	}

	void clean() 
	{
		SDL_DestroyTexture(this->bulletTexture);
	}

	
private:
	SDL_Renderer* renderer;
	SDL_Texture* bulletTexture;
	vector<Bullet> bullets;

	Player* player;

	int maxShots = 3;
	//int currentShot = 0;

	const int SHOOT_TIMER_MS = 300;

	unsigned int lastShot = 0;

	const float BULLET_VELOCITY = 0.05;

};

