#include "Sprite.h"
#include "Game.h"
#include <SDL3/SDL_image.h>
#include <iostream>

Sprite::Sprite() : texture(nullptr), width(0), height(0) {
	clipRect.x = 0;
	clipRect.y = 0;
	clipRect.w = 0;
	clipRect.h = 0;
}

Sprite::Sprite(std::string file) : texture(nullptr), width(0), height(0) {
	clipRect.x = 0;
	clipRect.y = 0;
	clipRect.w = 0;
	clipRect.h = 0;
	Open(file);
}

Sprite::~Sprite() {
	if (texture != nullptr) {
		SDL_DestroyTexture(texture);
		texture = nullptr;
	}
}

void Sprite::Open(std::string file) {
	if (texture != nullptr) {
		SDL_DestroyTexture(texture);
		texture = nullptr;
	}

	SDL_Renderer* renderer = Game::GetInstance().GetRenderer();
	texture = IMG_LoadTexture(renderer, file.c_str());

	if (IMG_LoadGPUTexture == nullptr) {
		std::cerr << "Erro ao carregar textura: " << file << " - " << SDL_GetError() << std::endl;
		return;
	}

	float w = 0.0f, h = 0.0f;
	if (!SDL_GetTextureSize(texture, &w, &h)) {
		std::cerr << "Erro ao consultar dimensões: " << SDL_GetError() << std::endl;
	}

	width = static_cast<int>(w);
	height = static_cast<int>(h);

	SetClip(0, 0, width, height);
}

void Sprite : SetClip(int x, int y, int w, int h) {
	clipRect.x = x;
	clipRect.y = y;
	clipRect.w = w;
	clipRect.h = h;
}

void Sprite::Render(int x, int w) {
	if (texture == nullptr) {
		return;
	}

	SDL_Renderer* renderer = Game::GetInstance().GetRenderer();

	SDL_FRect srcrect;
	srcrect.x = static_cast<float>(clipRect.x);
	srcrect.y = static_cast<float>(clipRect.y);
	srcrect.h = static_cast<float>(clipRect.h);
	srcrect.w = static_cast<float>(clipRect.w);

	SDL_FRect dstrect;
	dstrect.x = static_cast<float>(x);
	dstrect.y = static_cast<float>(y);
	dstrect.w = static_cast<float>(clipRect.w);
	dstrect.h = static_cast<float>(clipRect.h);
	
	SDL_RenderTexture(renderer, texture, &srcrect, &dstrect);
}

int Sprite::GetWidth() {
	return width;
}

int Sprite::GetHeight() {
	return height;
}

bool Sprite::IsOpen() {
	return texture != nullptr;
}