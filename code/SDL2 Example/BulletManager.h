#pragma once

#include <SDL.h>
#include <SDL_image.h>

#include <vector>
#include <math.h>
#include <algorithm>

#include "Player.h"
#include "TiledMap.h"
#include "Enemy.h"
#include "EnemyManager.h"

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
	int currentScore = 0;

	BulletManager(SDL_Renderer* renderer, Player* player, EnemyManager* enemyManager): renderer(renderer), player(player), enemyManager(enemyManager)
	{
		if (player == nullptr) {
			std::cerr << "Player is nullptr in BulletManager constructor!" << std::endl;
		}
		if (enemyManager == nullptr) {
			std::cerr << "EnemyManager is nullptr in BulletManager constructor!" << std::endl;
		}
	}

	void init() 
	{
		SDL_Surface* surface = IMG_Load("assets/bullet2.png");
		this->bulletTexture = SDL_CreateTextureFromSurface(this->renderer, surface);
		SDL_FreeSurface(surface);
	}

	void update() 
	{
		for (auto& b : bullets) {
			b.x += cos(b.rotation) * BULLET_VELOCITY;
			b.y -= sin(-b.rotation) * BULLET_VELOCITY;
			b.distance += BULLET_VELOCITY;

			std::cout << "Bullet position: (" << b.x << ", " << b.y << ")\n";
			SDL_Rect bulletRect = { (int)b.x, (int)b.y, 13, 13 };

			if (checkBulletCollision(bulletRect)) {
				b.distance = 751;
			}

			// Ensure enemyManager is valid before using it
			if (enemyManager != nullptr) {
				for (auto& enemy : enemyManager->getEnemies()) {
					SDL_Rect enemyRect = enemy.getRect();
					if (check_BulletCollison(bulletRect, enemyRect)) {
						// Enemy is hit by the bullet, destroy it
						enemyManager->destroyEnemy(&enemy); // Assuming a function that destroys the enemy
						currentScore++;
						b.distance = 751; // Remove the bullet after collision
						std::cout << "Hit\n";
						break;  // Stop checking once the bullet hits an enemy
					}
				}
			}
		}

		// Remove bullets that are out of range
		auto remove = std::remove_if(bullets.begin(), bullets.end(), [this](const Bullet& b) {
			if (b.distance > 750) {
				if (currentShot > 0) {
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
		if (SDL_GetTicks() - lastShot > SHOOT_TIMER_MS && currentShot < maxShots) {
			if (player != nullptr) {  // Ensure player is valid
				bullets.push_back(Bullet{
					(float)player->getX() + 36 + (36 * cos(player->getAngle())),
					(float)player->getY() + 19 - (19 * sin(-player->getAngle())),
					player->getAngle(),
					0.0f
				});

				lastShot = SDL_GetTicks();
				std::cout << "Bullet fire at " << lastShot << " ms\n";
				currentShot++;
			}
			else {
				std::cerr << "Player is nullptr when firing bullet!" << std::endl;
			}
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
	EnemyManager* enemyManager;

	int maxShots = 3;
	//int currentShot = 0;


	const int SHOOT_TIMER_MS = 300;

	unsigned int lastShot = 0;

	const float BULLET_VELOCITY = 0.05;

};

