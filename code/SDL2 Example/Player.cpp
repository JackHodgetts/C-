#include "Player.h"

Player::Player(SDL_Renderer* sdlRenderer) 
{
	renderer = sdlRenderer;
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
}

void Player::render() 
{
	SDL_Rect destRect = { 100, 100, 100, 100 };
	SDL_RenderCopy(renderer, texture, nullptr, nullptr);
}

void Player::update() 
{

}

void Player::clean() 
{
	SDL_DestroyTexture(texture);
}
