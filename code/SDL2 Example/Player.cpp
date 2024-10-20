#include "Player.h"

Player::Player(SDL_Renderer* sdlRenderer)
{
	renderer = sdlRenderer;
	windowWidth = 800;
	windowHeight = 600;

}

/*Player::Player(SDL_Renderer* sdlRenderer, int _windowWidth, int _windowHeight)
{
	renderer = sdlRenderer;

	windowWidth = _windowWidth;
	windoeHeight = _windowHeight;
}*/	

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
}

void Player::update() 
{

}

void Player::clean() 
{
	SDL_DestroyTexture(texture);
}
