#include "EnemyManager.h"
#include "Enemy.h"

EnemyManager::EnemyManager(SDL_Renderer* sdlRenderer) : renderer(sdlRenderer) {
    
    if (renderer == nullptr) {
        std::cerr << "Renderer is nullptr!" << std::endl;
    }
}

void EnemyManager::spawnEnemy(float x, float y) {

    if (renderer == nullptr) {
        std::cerr << "Renderer is nullptr when trying to spawn enemy!" << std::endl;
        return;
    }

    enemies.emplace_back(renderer);
    enemies.back().init();
    enemies.back().setPosition(x, y); // Add this setter in `Enemy` class
}

void EnemyManager::destroyEnemy(Enemy* enemy)
{
    if (enemy == nullptr) {
        std::cerr << "Attempted to destroy a null enemy!" << std::endl;
        return;
    }

    auto it = std::find_if(enemies.begin(), enemies.end(), [enemy](const Enemy& e) {
        return &e == enemy;  // Compare pointers to the same object
    });

    if (it != enemies.end()) {
        it->clean(); // Clean up enemy resources
        enemies.erase(it); // Remove the enemy from the vector
    }
}

void EnemyManager::update() {
    // Update enemy logic here (if needed)
}

void EnemyManager::render() {
    for (auto& enemy : enemies) {
        enemy.render();
    }
}

bool EnemyManager::isAllEnemiesDestroyed() const {
    return enemies.empty(); // If vector is empty, all enemies are destroyed
}

void EnemyManager::clean() {
    for (auto& enemy : enemies) {
        enemy.clean();
    }
    enemies.clear();
}

//std::vector<Enemy>& EnemyManager::getEnemies() {
//    return enemies;
//}