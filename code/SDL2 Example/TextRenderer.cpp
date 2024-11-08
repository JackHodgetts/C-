/*#include "TextRenderer.h"
#include <iostream>


TextRenderer::TextRenderer(string PathToTTF_File, int fontsize) 
{
	if (TFF_Init() < 0)
	{
		cout << "Unable to initialise SDL2_TTF\n";
		cout << SDL_GetError();

		throw runtime_error("Failed to initalise SDL2_TFF");

	}

	font = TTF_OpenFont(PathToTTF_File.c_str(), fontsize);

	if (font == nullptr) 
	{
		cout << "Unable to load font" << PathToTTF_File << "\n";

		throw runtime_error("Failed to load font" + PathToTTF_File);
	}
}

TextRenderer::~TextRenderer()
{
	TTF_CloseFont(font);
}

void TextRenderer::RenderText(SDL_Renderer* renderer, string textToRender, int x, int y, SDL_Color textColour)
{
	SDL_Surface* surfaceText = TTF_RenderText_Solid(font, textToRender.c_str(), textColour);

	if (surfaceText == nullptr) 
	{
		throw runtime_error("Failed to create surface for text " + textToRender);
	}

	SDL_Texture* texText = SDL_CreateTextureFromSurface(renderer, surfaceText);

	SDL_Rect dstRect = { x, y, surfaceText->w, surfaceText->h };

	SDL_RenderCopy(renderer, texText, nullptr, &dstRect);

	SDL_DestroyTexture(texText);

	SDL_FreeSurface(surfaceText);
}

void TextRenderer::SetFontSize(int newSize)
{
	TTF_SetFontSize(font, newSize);
}*/
