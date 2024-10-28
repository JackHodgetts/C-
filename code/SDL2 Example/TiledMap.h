#pragma once

#include <SDL.h>
#include <iostream>
#include <SDL_image.h>


const int mapWidth = 4;
const int mapHeight = 4;
const int map[mapHeight][mapWidth] =
{
	{1, 1, 1, 1},
	{1, 0, 0, 1},
	{1, 0, 0, 1},
	{1, 1, 1, 1}
};



class TiledMap
{
public:
	TiledMap(SDL_Renderer* sdlRenderer, std::string tileMapfilename);

	int init();
	void clean();
	void render();

private:

	const int sourceTileSizePx = 70;
	const int tileWidth = 180;
	const int tileHeight = 160;

	std::string filename;
	SDL_Renderer* renderer;
	SDL_Texture* texture;

};

