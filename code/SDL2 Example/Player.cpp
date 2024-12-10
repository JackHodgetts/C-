#include "Player.h"
#include "TiledMap.h"

Player::Player(SDL_Renderer* sdlRenderer) : x(100), y(100)
{
	renderer = sdlRenderer;
	windowWidth = 800;
	windowHeight = 600;

}

void Player::init() //Player initalize - 7ms
{
	SDL_Surface* image = IMG_Load("./assets/player2.png"); 

	if (image == nullptr) {
		std::cout << "Could not load image. \n";

		return;
	}

	texture = SDL_CreateTextureFromSurface(renderer, image);

	SDL_FreeSurface(image);
	
	if (texture == nullptr) 
	{
		std::cout << "Failed to create texture: " << SDL_GetError() << std::endl;
	}


}

void Player::render() //Player render - 1ms
{
	portion.x = x;
	portion.y = y;
	portion.w = tileWidth;	
	portion.h = tileHeight;

	portion.w = 72;
	portion.h = 50;


	SDL_Point center = { portion.w / 2, portion.h / 2 };
	
	SDL_RenderCopyEx(renderer, texture, nullptr, &portion, angle * (180.0 / M_PI), &center, SDL_FLIP_NONE);
}

void Player::update() 
{

}

//Testing

void Player::moveForward() 
{
	int newX = x + (int)(moveSpeed * cos(angle));
	int newY = y + (int)(moveSpeed * sin(angle));

	x = newX;
	portion.x = x; 

	if (checkCollision(portion))
	{
		x -= (int)(moveSpeed * cos(angle));
		portion.x = x;
	}

	y = newY;
	portion.y = y; 

	if (checkCollision(portion))
	{
		y -= (int)(moveSpeed * sin(angle));
		portion.y = y;
	}
}

void Player::moveBackward() 
{
	int newX = x - (int)(moveSpeed * cos(angle));
	int newY = y - (int)(moveSpeed * sin(angle));

	x = newX;
	portion.x = x; 

	if (checkCollision(portion))
	{
		x += (int)(moveSpeed * cos(angle));
		portion.x = x; 
	}

	y = newY;
	portion.y = y; 

	if (checkCollision(portion))
	{
		y += (int)(moveSpeed * sin(angle));
		portion.y = y;
	}
}

void Player::rotateRight() 
{
	angle += 0.2f;
	if (angle > 2 * M_PI) 
	{	
		angle -= 2 * M_PI;
	}
}

void Player::rotateLeft() 
{
	angle -= 0.2f;
	if (angle < 0.0f) 
	{
		angle += 2 * M_PI;
	}
}

void Player::clean() 
{
	SDL_DestroyTexture(texture);
}
