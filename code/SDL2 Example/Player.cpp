#include "Player.h"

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
	SDL_Rect portion = SDL_Rect();
	portion.x = x;
	portion.y = y;
	portion.w = 120;	
	portion.h = 120;

	float playerWidth = 0.15f * (float)windowWidth;
	portion.w = (int)playerWidth;
	portion.h = (int)playerWidth;
	SDL_RenderCopy(renderer, texture, nullptr, &portion);

	SDL_Point p = { portion.w / 2, portion.h / 2 };
	
	//SDL_RenderCopyEx()
}

void Player::update() 
{

}

void Player::clean() 
{
	SDL_DestroyTexture(texture);
}
