#include "Enemy.h"
#include <iostream>



Enemy::Enemy(SDL_Renderer* sdlRenderer) : x(500), y(450)
{
    renderer = sdlRenderer;
}

void Enemy::init()
{
    std::cout << "Trying to load image from: ./assets/Enemy.png\n";

    SDL_Surface* image = IMG_Load("./assets/Enemy.png");

    if (image == nullptr) {
        std::cout << "Could not load image. " << IMG_GetError() << "\n";

        return;
    }

    std::cout << "Image loaded successfully!\n";

    if (renderer == nullptr) {
        std::cout << "Renderer is not initialized: " << SDL_GetError() << "\n";
        SDL_FreeSurface(image);
        return;
    }

    texture = SDL_CreateTextureFromSurface(renderer, image);

    SDL_FreeSurface(image);

    if (texture == nullptr)
    {
        std::cout << "Failed to create texture: " << SDL_GetError() << std::endl;
        std::cout << "Error here"  "\n";
    }

    std::cout << "Texture created successfully!\n";
}

void Enemy::render()
{

    if (texture == nullptr) {
        std::cerr << "Enemy texture is nullptr!" << std::endl;
        return;
    }

    portion.x = x;
    portion.y = y;
    portion.w = tileWidth;
    portion.h = tileHeight;

    portion.w = 72;
    portion.h = 50;

    SDL_Point center = { portion.w / 2, portion.h / 2 };

    SDL_RenderCopyEx(renderer, texture, nullptr, &portion, angle * (180.0 / M_PI), &center, SDL_FLIP_NONE);
}



void Enemy::setPosition(float newX, float newY) {
    x = newX;
    y = newY;
}

SDL_Rect Enemy::getRect() const
{

    if (x < 0 || y < 0) {
        std::cerr << "Invalid Enemy position!" << std::endl;
    }

    SDL_Rect enemyRect = { (int)x, (int)y, 72, 50 }; // Adjust the width/height as needed
    return enemyRect;
}

bool checkPlayerCollision(SDL_Rect playerRect, SDL_Rect enemyRect)
{
    // Check if the player rectangle intersects with the enemy rectangle
    if (SDL_HasIntersection(&playerRect, &enemyRect)) {
        std::cout << "Player collided with enemy!" << std::endl;
        return true;
    }
    return false;
}

bool check_BulletCollison(SDL_Rect bulletRect, SDL_Rect enemyRect)
{
    if (&bulletRect == nullptr || &enemyRect == nullptr) {
        std::cerr << "Null pointer passed to collision check!" << std::endl;
        return false;
    }

    // Debug output
    std::cout << "Bullet: (" << bulletRect.x << ", " << bulletRect.y << "), "
        << "Enemy: (" << enemyRect.x << ", " << enemyRect.y << ")" << std::endl;

    if (SDL_HasIntersection(&bulletRect, &enemyRect)) {
        std::cout << "bullet collided with enemy!" << std::endl;
        return true;
    }
    return false;
}


void Enemy::clean()
{
    if (texture != nullptr) {
        SDL_DestroyTexture(texture);
        texture = nullptr; // Set the texture to nullptr after destroying it
    }
}
