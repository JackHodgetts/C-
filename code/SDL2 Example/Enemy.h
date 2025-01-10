#pragma once

#include "AStarSearch.h"
#include "Player.h"
#include "TiledMap.h"
#include <vector>

class Enemy {
public:

    Enemy(SDL_Renderer* sdlRenderer);

    Enemy(float startX, float startY);

    void update(const Player& player, const TiledMap& tiledMap);
    void init();
    void render();
    void clean();
    void shoot(const Player& player);

    float getX() const { return x; }
    float getY() const { return y; }

private:


    float x, y;
    float speed = 0.5f;
    float angle = 0.0f;
    float shootCooldown = 1.5f;
    float timeSinceLastShot = 0.0f;

    std::vector<Node> path;

    SDL_Rect portion;
    SDL_Renderer* renderer;
    SDL_Texture* texture;

    void moveAlongPath();
};