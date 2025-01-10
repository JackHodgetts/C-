#include "Enemy.h"
#include <iostream>

Enemy::Enemy(float startX, float startY) : x(startX), y(startY) {}

Enemy::Enemy(SDL_Renderer* sdlRenderer) : x(500), y(450)
{
    renderer = sdlRenderer;
}

void Enemy::update(const Player& player, const TiledMap& tilemap) {
    Node start = { x, y, 0, 0, 0, 0, 0 };
    Node goal = { player.getX(), player.getY(), 0, 0, 0, 0, 0 };

    int startGridX = static_cast<int>(start.x / tileWidth);
    int startGridY = static_cast<int>(start.y / tileHeight);

    int goalGridX = static_cast<int>(goal.x / tileWidth);
    int goalGridY = static_cast<int>(goal.y / tileHeight);

    std::cout << "Start position: (" << start.x << ", " << start.y << ")\n";
    std::cout << "Goal position: (" << goal.x << ", " << goal.y << ")\n";

    std::cout << "Start tile walkable: " << tilemap.isWalkable(start.x, start.y) << "\n";
    std::cout << "Goal tile walkable: " << tilemap.isWalkable(goal.x, goal.y) << "\n";

    if (!isValid(tilemap, start.x, start.y) || !isValid(tilemap, goal.x, goal.y)) {
        std::cout << "Start or goal is not walkable.\n";
        return;
    }

    if (hasLineOfSight(tilemap, x, y, player.getX(), player.getY())) {
        shoot(player);
    }
    else {
        path = aStar(tilemap, start, goal);

        std::cout << "Path found: " << path.size() << " nodes\n";

        moveAlongPath();
    }
}

void Enemy::moveAlongPath() {
    if (!path.empty()) {
        Node next = path.front();
        float dx = next.x - x;
        float dy = next.y - y;
        float length = std::sqrt(dx * dx + dy * dy);

        if (length > 0.5f) {
            x += (dx / length) * speed;
            y += (dy / length) * speed;
        }
        else {
            path.erase(path.begin());
        }
    }
}

void Enemy::shoot(const Player& player) {
    if (timeSinceLastShot >= shootCooldown) {
        std::cout << "Enemy at (" << x << ", " << y << ") fires at player!\n";
        timeSinceLastShot = 0.0f;
    }
    timeSinceLastShot += 0.016f;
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

    portion.x = x;
    portion.y = y;
    portion.w = tileWidth;
    portion.h = tileHeight;

    portion.w = 72;
    portion.h = 50;


    SDL_Point center = { portion.w / 2, portion.h / 2 };

    std::cout << "Rendering enemy at: (" << x << ", " << y << ")\n";

    SDL_RenderCopyEx(renderer, texture, nullptr, &portion, angle * (180.0 / M_PI), &center, SDL_FLIP_NONE);
}

void Enemy::clean() 
{
    SDL_DestroyTexture(texture);
}