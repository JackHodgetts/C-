#pragma once


#include "Player.h"
#include "Map.cpp"
#include <vector>


class Enemy
{
public:
    Enemy(float startX, float startY);

    void update(const Player& player, const Map& map);
    void render();
    void shoot(const Player& player);

    float getX() const { return x; }
    float getY() const { return y; }

private:
    float x, y;
    float speed = 0.05f;
    float shootCooldown = 1.5f;
    float timeSinceLastShot = 0.0f;

    std::vector<Node> path;

    void moveAlongPath();
};

