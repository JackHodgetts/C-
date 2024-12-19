#include <SDL.h>
#include <SDL_ttf.h>
#include <iostream>


#pragma once
class HealthBar
{

public:

	HealthBar(SDL_Renderer* r, int maxHp, int pixelWidth) {
		this->maxHp = maxHp;
		this->currentHp = maxHp;
		this->pixelWidth = pixelWidth;
		this->renderer = r;
	}

	void setHp(int hp) {
		if (hp < 0)
			hp = 0;
		if (hp > maxHp)
			hp = maxHp;
		this->currentHp = hp;
	}

	int getHp() { return currentHp; }

	void draw(int x, int y) {
		SDL_Rect healthBackground = { x, y, pixelWidth, 25 };
		SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);  // Red background for the health bar
		SDL_RenderFillRect(renderer, &healthBackground);

		float unitFactor = (float)pixelWidth / (float)maxHp;
		int hpWidth = currentHp * unitFactor;
		SDL_Rect healthBar = { x, y, hpWidth, 25 };  // Health bar width based on currentHp
		SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);  // Green health bar
		SDL_RenderFillRect(renderer, &healthBar);
	}
private:
	int maxHp, pixelWidth, currentHp;
	SDL_Renderer* renderer;
};

