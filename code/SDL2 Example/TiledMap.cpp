#include "TiledMap.h"
#include "Player.h"
#include "Map.h"

TiledMap::TiledMap(SDL_Renderer* sdlRenderer, std::string tileMapfilename): renderer(sdlRenderer), filename(tileMapfilename)
{
	renderer = sdlRenderer;
	filename = tileMapfilename;
}

int TiledMap::init() {
	SDL_Surface* image = IMG_Load("./assets/TileMap.png");
	if (!image) {
		std::cerr << "Failed to load tileset image: " << filename << " - " << IMG_GetError() << std::endl;
		return -1;
	}

	texture = SDL_CreateTextureFromSurface(renderer, image);
	SDL_FreeSurface(image);

	if (!texture) {
		std::cerr << "Failed to create texture from surface: " << SDL_GetError() << std::endl;
		return -1;
	}

	std::cout << "Tileset texture loaded successfully: " << filename << std::endl;

	if (!loadTileMapFromFile(filename)) {
		return -1;
	}

	return 0;
}

void TiledMap::render() {
	if (!texture) {
		std::cerr << "Error: texture is NULL in render()" << std::endl;
		return;
	}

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

			if (SDL_RenderCopy(renderer, texture, &sourceRect, &renderRect) != 0) {
				std::cerr << "SDL_RenderCopy failed: " << SDL_GetError() << std::endl;
			}
		}
	}
}


bool TiledMap::loadTileMapFromFile(std::string levelFile) {
	std::ifstream file(levelFile);
	if (!file.is_open()) {
		std::cerr << "Failed to open tilemap file: " << levelFile << std::endl;
		return false;
	}

	std::cout << "Successfully opened tilemap file: " << levelFile << std::endl;

	for (int i = 0; i < mapHeight; ++i) {
		for (int j = 0; j < mapWidth; ++j) {
			if (!(file >> map[i][j])) {
				std::cerr << "Invalid map data in file." << std::endl;
				return false;
			}
		}
	}

	file.close();
	return true;
}


bool checkCollision(SDL_Rect portion) { // Optimized
	int startX = portion.x / tileWidth;
	int startY = portion.y / tileHeight;
	int endX = (portion.x + portion.w) / tileWidth;
	int endY = (portion.y + portion.h) / tileHeight;

	for (int i = startY; i <= endY; i++) {
		for (int j = startX; j <= endX; j++) {
			if (i >= 0 && i < mapHeight && j >= 0 && j < mapWidth) {
				int t = map[i][j];
				if (t == 1 || t == 2) { // Collidable tiles
					SDL_Rect wallRect = { j * tileWidth, i * tileHeight, tileWidth, tileHeight };
					if (SDL_HasIntersection(&portion, &wallRect)) {
						return true;
					}
				}
			}
		}
	}
	return false;
}

bool checkBulletCollision(SDL_Rect dest) { // Optimized
	int startX = dest.x / tileWidth;
	int startY = dest.y / tileHeight;
	int endX = (dest.x + dest.w) / tileWidth;
	int endY = (dest.y + dest.h) / tileHeight;

	for (int i = startY; i <= endY; i++) {
		for (int j = startX; j <= endX; j++) {
			if (i >= 0 && i < mapHeight && j >= 0 && j < mapWidth) {
				int t = map[i][j];
				if (t == 1 || t == 2) { // Collidable tiles
					SDL_Rect wallRect = { j * tileWidth, i * tileHeight, tileWidth, tileHeight };
					if (SDL_HasIntersection(&dest, &wallRect)) {
						std::cout << "Bullet collided with wall at: (" << wallRect.x << ", " << wallRect.y << ")\n";
						return true;
					}
				}
			}
		}
	}
	return false;
}

void TiledMap::clean()
{
	if (texture) 
	{
		SDL_DestroyTexture(texture);
		texture = nullptr;
	}
}