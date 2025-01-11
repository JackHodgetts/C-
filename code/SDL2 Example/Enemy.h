#pragma once

#include "AStarSearch.h"
#include "Player.h"
#include "TiledMap.h"
#include <SDL.h>
#include <SDL_image.h>
#include <vector>

bool checkPlayerCollision(SDL_Rect playerRect, SDL_Rect enemyRect);
bool check_BulletCollison(SDL_Rect bulletRect, SDL_Rect enemyRect);

class Enemy {
public:

    Enemy(SDL_Renderer* sdlRenderer);

    void init();
    void render();
    void clean();

    void setPosition(float newX, float newY);

    float getX() const { return x; }
    float getY() const { return y; }

    SDL_Rect getRect() const;

private:

    float x, y;
    float speed = 0.05f;
    float angle = 0.0f;
    float shootCooldown = 1.5f;
    float timeSinceLastShot = 0.0f;

    SDL_Rect portion;
    SDL_Renderer* renderer;
    SDL_Texture* texture;
};