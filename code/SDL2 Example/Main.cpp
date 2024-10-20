#include <iostream>
#define SDL_MAIN_HANDLED
#include <SDL.h>
#include "GameLoop.h"


int main() 
{
	GameLoop gameLoop = GameLoop();

	if (gameLoop.init() < 0) 
	{
		return 1;
	}

	while (gameLoop.keepAlive()) {
		gameLoop.update();
		gameLoop.render();
	}

	gameLoop.clean();

	return 0;
}

/*int main(int argc, char* argv[])
{
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
		std::cout << "Error: " << SDL_GetError();

		return -1;
	}

	SDL_Window* window = SDL_CreateWindow("title", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, 0); //Making the Window
	SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED); //Making the renderer
	
	SDL_SetRenderDrawColor(renderer, 68, 230, 60, 255); //Setting the colour of the screen that the renderer shows
	SDL_RenderClear(renderer); 

	SDL_RenderPresent(renderer); //Presenting the renderer to the screen

	if (window == nullptr) {
		std::cout << "Something went wrong creating window! " << SDL_GetError() << "\n";

		return -2;
	}

	if (!renderer) {
		std::cout << "Error creating renderer:" << SDL_GetError() << std::endl;
		return false;
	}

	SDL_Surface* playerImg = SDL_LoadBMP("./player.bmp"); //Making the player image for a surface
	SDL_Texture* playerTex = SDL_CreateTextureFromSurface(renderer, playerImg); //Taking the player image as a surface and making it a texture

	SDL_Rect srcrect = { 0, 0, playerImg->w, playerImg->h };

	int x = 800 / 2;
	int y = 600 / 2;
	SDL_Rect desrect = { 800 / 2, 600 / 2, playerImg->w, playerImg->h };


	while (true) 
	{
		SDL_Event evt;

		if (SDL_PollEvent(&evt)) 
		{
			if (evt.type == SDL_QUIT) 
			{
				break;
			}

			if (evt.type == SDL_KEYDOWN) 
			{
				
				if (evt.key.keysym.scancode == SDL_SCANCODE_RIGHT)
				{
					x = x + 5; //Move right
				}

				if (evt.key.keysym.scancode == SDL_SCANCODE_LEFT)
				{
					x = x - 5; //Move left
				}

				if (evt.key.keysym.scancode == SDL_SCANCODE_DOWN)
				{
					y = y + 5; //Move Down
				}

				if (evt.key.keysym.scancode == SDL_SCANCODE_UP)
				{
					y = y - 5; //Move Up
				}
			}
		}

		desrect = { x, y, playerImg->w, playerImg->h };

		SDL_SetRenderDrawColor(renderer, 68, 230, 60, 255); //Re renderer the position that the player was on
		SDL_RenderClear(renderer);

		SDL_RenderCopy(renderer, playerTex, &srcrect, &desrect);

		SDL_RenderPresent(renderer);

		SDL_Delay(17);
	}

	SDL_FreeSurface(playerImg); 
	SDL_DestroyTexture(playerTex); //Destroying the texture

	SDL_DestroyWindow(window); //Destroying the window
	SDL_DestroyRenderer(renderer); //Destorying the renderer
	return 0;
}*/