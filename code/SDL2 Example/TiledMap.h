#pragma once

#include <SDL.h>
#include <iostream>
#include <SDL_image.h>


const int mapWidth = 10;
const int mapHeight = 10;
const int map[mapHeight][mapWidth] =
{
	{1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 2, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 2, 0, 0, 0, 2, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 2, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 0, 0, 0, 2, 2, 2, 0, 0, 1},
	{1, 0, 0, 0, 0, 0, 0, 0, 0, 1},
	{1, 1, 1, 1, 1, 1, 1, 1, 1, 1}
};

bool checkCollision(SDL_Rect portion);
const int tileWidth = 70;
const int tileHeight = 70;

bool checkBulletCollision(SDL_Rect dest);


class TiledMap
{
public:
	TiledMap(SDL_Renderer* sdlRenderer, std::string tileMapfilename);

	int init();
	void clean();
	void render();

private:

	const int sourceTileSizePx = 70;

	std::string filename;
	SDL_Renderer* renderer;
	SDL_Texture* texture;

};

