#include <iostream>
#define SDL_MAIN_HANDLED
#include <SDL.h>


const int screenWidth = 800;
const int screenHeight = 600;

int main()
{
	SDL_Window* window = nullptr;
	SDL_Surface* screenSurface = nullptr;

	if (SDL_Init(SDL_INIT_VIDEO) < 0) 
	{
		std::cout << "could not initialize SDL2!" << std::endl;
		std::cout << SDL_GetError() << std::endl;
		return 1;
	}

	window = SDL_CreateWindow
	
	(
		"hello_sdl2",
		SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
		screenWidth, screenHeight,
		SDL_WINDOW_SHOWN
	);
	
	if (window == NULL) 
	{
		std::cout << "could not initialise window!" << std::endl;
		std::cout << SDL_GetError() << std::endl;
		return 1;
	}
	
	screenSurface = SDL_GetWindowSurface(window);
	SDL_FillRect(screenSurface, NULL, SDL_MapRGB(screenSurface->format, 144, 238, 144));
	SDL_UpdateWindowSurface(window);

	bool quitting = false;
	while (!quitting) 
	{
		SDL_Event e;
		while (SDL_PollEvent(&e)) 
		{
			if (e.type == SDL_QUIT) 
			{
				quitting = true;
			}
		}

		if (e.type == SDL_KEYDOWN) {
			switch (e.key.keysym.scancode) {
			case SDL_SCANCODE_Q:
				break;
			}
		}
	}

	SDL_DestroyWindow(window);
	SDL_Quit();
	return 0;
}

/*int main()
{
	if (SDL_Init(SDL_INIT_EVERYTHING) < 0) 
	{
		std::cout << "Something went wrong! " << SDL_GetError() << "\n";

		return -1;
	}

	SDL_Window* window = SDL_CreateWindow("My First SDL2", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);

	if (window == nullptr) {
		std::cout << "Something went wrong creating window! " << SDL_GetError() << "\n";

		return -2;
	}

	SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

	if (!renderer) {
		std::cout << "Error creating renderer:" << SDL_GetError() << std::endl;
		return false;
	}

	SDL_Surface* heroImg = SDL_LoadBMP("./hero.bmp");

	SDL_Texture* heroTex = SDL_CreateTextureFromSurface(renderer, heroImg);

	SDL_Rect srcRect = { 0, 0, heroImg->w, heroImg->h };

	int x = 800 / 2;
	int y = 600 / 2;
	SDL_Rect destRect = { 800 / 2, 600 / 2, heroImg->w, heroImg->h };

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
					x = x + 1;
				}
			}
		}

		//x = x + 1;

		destRect = { x, y, heroImg->w, heroImg->h };

		SDL_RenderCopy(renderer, heroTex, &srcRect, &destRect);

		SDL_RenderPresent(renderer);

		SDL_Delay(17);
	}

	SDL_FreeSurface(heroImg);

	SDL_DestroyTexture(heroTex);

	SDL_DestroyRenderer(renderer);

	SDL_DestroyWindow(window);

	return 0;
}*/