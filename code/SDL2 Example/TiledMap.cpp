#include "TiledMap.h"
#include "Player.h"

TiledMap::TiledMap(SDL_Renderer* sdlRenderer, std::string tileMapfilename)
{
	renderer = sdlRenderer;
	filename = tileMapfilename;
}

int TiledMap::init() //Tiledmap init - 7ms
{
	SDL_Surface* image = IMG_Load(filename.c_str());
	texture = SDL_CreateTextureFromSurface(renderer, image);
	SDL_FreeSurface(image);
	return 0;

}

void TiledMap::render()
{

	for (int i = 0; i < mapHeight; i++) {
		for (int j = 0; j < mapWidth; j++) {

			SDL_Rect sourceRect;
			sourceRect.x = (map[i][j] % 6) * sourceTileSizePx;
			sourceRect.y = (map[i][j] / 6) * sourceTileSizePx;
			sourceRect.h = sourceTileSizePx;
			sourceRect.w = sourceTileSizePx;

			SDL_Rect renderRect;
			renderRect.x = j * tileWidth;
			renderRect.y = i * tileHeight;
			renderRect.h = tileHeight;
			renderRect.w = tileWidth;

			SDL_RenderCopy(renderer, texture, &sourceRect, &renderRect);

		}
	}
}

bool checkCollision(SDL_Rect portion)
{

	for (int i = 0; i < mapHeight; i++)
	{
		for (int j = 0; j < mapWidth; j++)
		{
			int t = map[i][j];
			if (t == 1 || t == 2)
			{
				SDL_Rect wallRect;
				wallRect.x = j * tileWidth;
				wallRect.y = i * tileHeight;
				wallRect.h = tileHeight;
				wallRect.w = tileWidth;


				if (SDL_HasIntersection(&portion, &wallRect)) 
				{
					return true;
				}
			}
		}
	}
	return false;
}

bool checkBulletCollision(SDL_Rect dest)
{

	for (int i = 0; i < mapHeight; i++)
	{
		for (int j = 0; j < mapWidth; j++)
		{
			int t = map[i][j];
			if (t == 1 || t == 2)
			{
				SDL_Rect wallRect;
				wallRect.x = j * tileWidth;
				wallRect.y = i * tileHeight;
				wallRect.h = tileHeight;
				wallRect.w = tileWidth;


				if (SDL_HasIntersection(&dest, &wallRect))
				{
					std::cout << "Bullet collided with wall at: (" << wallRect.x << ", " << wallRect.y << ")\n";
					return true;
				}
			}
		}
	}
	return false;
}

void TiledMap::clean()
{

}