#pragma once

#include <SDL.h>
#include <iostream>
#include <SDL_image.h>
#include <fstream>
#include <string>
#include <vector>


bool checkCollision(SDL_Rect portion);

const int tileWidth = 70;
const int tileHeight = 70;

extern const int mapWidth;
extern const int mapHeight;
extern int map[10][10];

bool checkBulletCollision(SDL_Rect dest);


class TiledMap
{
public:
	TiledMap(SDL_Renderer* sdlRenderer, std::string tileMapfilename);

	int init();
	void clean();
	void render();

	int getWidth() const { return mapWidth; }
	int getHeight() const { return mapHeight; }
	bool isWalkable(float x, float y) const;

private:

	bool loadTileMapFromFile();
	const int sourceTileSizePx = 70;

	std::string filename;
	SDL_Renderer* renderer;
	SDL_Texture* texture;

};

