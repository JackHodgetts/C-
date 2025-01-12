#pragma once

#include <SDL.h>
#include <iostream>
#include "Player.h"
#include "TiledMap.h"
#include "TextRenderer.h"
#include "BulletManager.h"
#include "HealthBar.h"
#include "Enemy.h"
#include "EnemyManager.h"
#include "SoundPlayer.h"

const int screenWeight = 1200;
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

	void loadNextLevel();

	void stopGame();

	void quitGame();

	SDL_Renderer* getRenderer()
	{
		return renderer;
	}

private:

	int currentLevel = 1;

	bool quit = false;
	bool gameWon = false;

	int remainingTime;
	Uint32 lastUpdateTime;

	SDL_Window* window;
	SDL_Surface* screenSurface;
	SDL_Renderer* renderer;
	TextRenderer* textRenderer;

	BulletManager* bm;
	HealthBar* healthBar;

	std::unique_ptr<TiledMap> tiledMap;

	Player* player;
	Enemy* enemy;
	EnemyManager* enemyManager;

	SoundPlayer* soundPlayer;
};

