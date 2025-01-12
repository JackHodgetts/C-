#pragma once

#include "Enemy.h"
#include <vector>
#include <SDL.h>
#include <SDL_image.h>

class Enemy;

class EnemyManager {
public:
    EnemyManager(SDL_Renderer* sdlRenderer);

    void spawnEnemy(float x, float y);
    void destroyEnemy(Enemy* enemy);
    void update();
    void render();
    void clean();

    bool isAllEnemiesDestroyed() const;

    std::vector<Enemy>& getEnemies() { return enemies; }

private:

    std::vector<Enemy> enemies;
    SDL_Renderer* renderer;
};
