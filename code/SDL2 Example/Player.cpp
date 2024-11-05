#include "Player.h"
#include "TiledMap.h"

Player::Player(SDL_Renderer* sdlRenderer)
{
	renderer = sdlRenderer;
	windowWidth = 800;
	windowHeight = 600;

}

void Player::init() 
{
	SDL_Surface* image = IMG_Load("./assets/player.bmp");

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

void Player::render() 
{
	portion.x = x + 82;
	portion.y = y + 72;
	portion.w = 120;	
	portion.h = 120;

	float playerWidth = 0.1f * (float)windowWidth;
	float playerHeight = 0.13f * (float)windowHeight;
	portion.w = (int)playerWidth;
	portion.h = (int)playerHeight;


	SDL_Point center = { portion.w / 2, portion.h / 2 };
	
	SDL_RenderCopyEx(renderer, texture, nullptr, &portion, angle * (180.0 / M_PI), &center, SDL_FLIP_NONE);
}

void Player::update() 
{

}

void Player::moveForward() 
{
	x += (int)(moveSpeed * cos(angle));
	y += (int)(moveSpeed * sin(angle));

	//portion.x += (int)(moveSpeed * cos(angle));
	//portion.y += (int)(moveSpeed * cos(angle));

	if (checkCollision(portion)) 
	{
		std::cout << "Check:)";
		x -= (int)(moveSpeed * cos(angle));
		y -= (int)(moveSpeed * sin(angle));
	}
}

void Player::moveBackward() 
{
	x -= (int)(moveSpeed * cos(angle));
	y -= (int)(moveSpeed * sin(angle));

	if (checkCollision(portion))
	{
		x += (int)(moveSpeed * cos(angle));
		y += (int)(moveSpeed * sin(angle));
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
	if (angle < 2 * M_PI) 
	{
		angle += 2 * M_PI;
	}
}

void Player::clean() 
{
	SDL_DestroyTexture(texture);
}
