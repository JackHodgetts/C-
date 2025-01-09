#pragma once
#include "Enemy.h"
#include <vector>

class EnemyManager {
public:
    void spawnEnemy(float x, float y);
    void updateEnemies(const Player& player, const map& map);
    void renderEnemies();

private:
    std::vector<Enemy> enemies;
};