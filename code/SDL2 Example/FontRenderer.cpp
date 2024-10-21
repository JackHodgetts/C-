#include "FontRenderer.h"

FontRenderer::FontRenderer(SDL_Renderer* sdlRenderer) 
{
	renderer = sdlRenderer;
}

void FontRenderer::init() 
{
	int init = TTF_Init();
	if (init != 0) {
		std::cout << SDL_GetError() << std::endl;
	}

	font = TTF_OpenFont("./assets/OpenSans-Regular.ttf", 12);
	if (font == NULL) 
	{
		std::cout << SDL_GetError() << std::endl;
	}
}

void FontRenderer::clean() 
{
	// frees up all of the resources used to render
	TTF_CloseFont(font);
}

void FontRenderer::render(std::string text) 
{
	SDL_Color colour = SDL_Color();
	colour.r = 120; //red
	colour.g = 0; //green
	colour.b = 60; //blue
	colour.a = 255; //trasparency

	//the following creates an image  representing the text that we input
	SDL_Surface* textImage = TTF_RenderText_Solid(font, text.c_str(), colour);

	//once we have an image, we can render it the same way like with the player
	SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, textImage);

	SDL_RenderCopy(renderer, texture, NULL, NULL);

	// since we rendered our text, the texture is needed
	// same with the image
	SDL_DestroyTexture(texture);
	SDL_FreeSurface(textImage);


}