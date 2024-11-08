/*#pragma once

#include <SDL_ttf.h>
#include <iostream>

using namespace std;

class TextRenderer
{

public:

	TextRenderer(string PathToTFF_File, int fontsize = 12);

	virtual ~TextRenderer();

	void RenderText(SDL_Renderer* renderer, string textToRender, int x = 0, int y = 0, SDL_Color textColour = { 255, 255, 255 });

	void SetFontSize(int newSize);

private:

	TTF_Font* font;
};*/

