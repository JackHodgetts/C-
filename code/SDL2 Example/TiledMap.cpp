#include "TiledMap.h"
#include "Player.h"
#include "Map.h"

TiledMap::TiledMap(SDL_Renderer* sdlRenderer, std::string tileMapfilename): renderer(sdlRenderer), filename(tileMapfilename)
{
	renderer = sdlRenderer;
	filename = tileMapfilename;
}

int TiledMap::init() //Tiledmap init - 7ms
{
	SDL_Surface* image = IMG_Load(filename.c_str());
	if (!image) {
		std::cerr << "Failed to load tileset: " << IMG_GetError() << std::endl;
		return -1;
	}
	texture = SDL_CreateTextureFromSurface(renderer, image);
	SDL_FreeSurface(image);

	// Load the tilemap data from the file
	if (!loadTileMapFromFile()) {
		return -1;
	}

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


bool TiledMap::loadTileMapFromFile() {
	std::ifstream file("./assets/level1.txt");
	if (!file.is_open()) {
		std::cerr << "Failed to open tilemap file: level1.txt" << std::endl;
		return false;
	}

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


bool checkCollision(SDL_Rect portion) {
	for (int i = 0; i < mapHeight; i++) {
		for (int j = 0; j < mapWidth; j++) {
			int t = map[i][j];
			if (t == 1 || t == 2) { // Collidable tiles
				SDL_Rect wallRect = { j * tileWidth, i * tileHeight, tileWidth, tileHeight };
				if (SDL_HasIntersection(&portion, &wallRect)) {
					return true;
				}
			}
		}
	}
	return false;
}

bool checkBulletCollision(SDL_Rect dest) {
	for (int i = 0; i < mapHeight; i++) {
		for (int j = 0; j < mapWidth; j++) {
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
	return false;
}

bool TiledMap::isWalkable(float x, float y) const {
	int tileX = static_cast<int>(x / tileWidth);
	int tileY = static_cast<int>(y / tileHeight);

	std::cout << "Checking tile (" << tileX << ", " << tileY << ") for position (" << x << ", " << y << ")\n";

	if (tileX < 0 || tileX >= mapWidth || tileY < 0 || tileY >= mapHeight) {
		std::cout << "Out of bounds! Tile (" << tileX << ", " << tileY << ") is out of bounds.\n";
		return false;
	}

	std::cout << "Tile value: " << map[tileY][tileX] << "\n";

	bool walkable = map[tileY][tileX] == 0;
	if (!walkable) {
		std::cout << "Tile (" << tileX << ", " << tileY << ") is not walkable.\n";
	}

	return walkable;
}

void TiledMap::clean()
{
	if (texture) 
	{
		SDL_DestroyTexture(texture);
		texture = nullptr;
	}
}