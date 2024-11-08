#include "GameLoop.h"

int GameLoop::init() 
{
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) 
	{
		std::cout << "could not initalize SDL.\n";
		std::cout << SDL_GetError() << "\n";

		return -1;
	}
		
	window = SDL_CreateWindow("Tank Blitz", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, screenWeight, screenHeight, SDL_WINDOW_SHOWN);

	if (window == nullptr) {
		std::cout << "Something went wrong creating window! " << SDL_GetError() << "\n";
		std::cout << SDL_GetError() << "\n";

		return -1;
	}

	renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
	SDL_SetRenderDrawColor(renderer, 68, 230, 60, 255);
	SDL_RenderClear(renderer);

	SDL_RenderPresent(renderer);

	if (renderer == nullptr) 
	{
		std::cout << "Error creating renderer:" << SDL_GetError() << std::endl;
		std::cout << SDL_GetError() << "\n";
			
		return -1;
		
	}

	player = new Player(renderer);

	player->init();

	//textRenderer = new TextRenderer("sonic_comic.tff", 28);

	fontRenderer = std::unique_ptr<FontRenderer>(new FontRenderer(renderer));
	fontRenderer->init();

	tiledMap = std::unique_ptr<TiledMap>(new TiledMap(renderer, "assets/TileMap.png"));
	tiledMap->init();

	return 0;
}

void GameLoop::render()
{
	SDL_RenderClear(renderer);
	tiledMap->render();
	player->render();
	//fontRenderer->render("Hello World!");
	SDL_RenderPresent(renderer);
}

void GameLoop::handleInput(SDL_Scancode& keyScanCode)
{
	switch (keyScanCode) {
	case SDL_SCANCODE_UP:
		player->moveForward();
		break;

	case SDL_SCANCODE_DOWN:
		player->moveBackward();
		break;

	case SDL_SCANCODE_RIGHT:

		player->rotateRight();
		break;

	case SDL_SCANCODE_LEFT:

		player->rotateLeft();
		break;

	default: 
		break;

	}

}

bool GameLoop::keepAlive()
{
	SDL_Event evt;

	while (SDL_PollEvent(&evt))
	{
		if (evt.type == SDL_QUIT)
		{
			return false;
		}

		if (evt.type == SDL_KEYDOWN)
		{
			handleInput(evt.key.keysym.scancode);
		}

	}

	return true;
}

void GameLoop::update() 
{

}


void GameLoop::clean()
{
	player->clean();
	fontRenderer->clean();
	tiledMap->clean();

	delete player;

	SDL_DestroyWindow(window);
	SDL_Quit();
}
