#include "Game.h"
#include "State.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_image.h>
#include <SDL3/SDL_mixer.h>
#include <iostream>
#include <cstdlib>

Game* Game::instance = nullptr;

Game& Game::GetInstance() {
	if (instance == nullptr) {
		instance = new Game("Luiz Otávio - 16/0134951", 1200, 900);
	}
	return *instance;
}

Game::Game(std::string title, int width, int height) {
	if (instance != nullptr) {
		std::cerr << "Erro: Tentativa de criar uma segunda instancia de Game!" << std::endl;
		std::exit(1);
	}


	// Inicializa subsistemas principais da SDL3
	if (!SDL_Init(SDL_INIT_VIDEO | SDL_INIT_AUDIO)) {
		std::cerr << "Falha ao inicializar a SDL: " << SDL_GetError() << std::endl;
		std::exit(1);
	}
	instance = this;

	// Inicializa subsistema de áudio na SDL3
	SDL_AudioSpec spec;
	SDL_zero(spec);
	spec.format = SDL_AUDIO_S16;
	spec.channels = 2;
	spec.freq = 44100;

	if (!Mix_OpenAudio(0, &spec)) {
		std::cerr << "Aviso no Mix_OpenAudio: " << SDL_GetError() << std::endl;
	}
	Mix_SetChannels(32);

	// Criacao da janela
	window = SDL_CreateWindow(title.c_str(), width, height, 0);
	if (window == nullptr) {
		std::cerr << "Falha ao criar janela: " << SDL_GetError() << std::endl;
		std::exit(1);
	}
	
	// Criação do renderizador acelerado
	renderer = SDL_CreateRenderer(window, nullptr);
	if (renderer == nullptr) {
		std::cerr << "Falha ao criar renderizador: " << SDL_GetError() << std::endl;
		std::exit(1);
	}

	// Instancia o estado inicial
	state = new State();
}

Game::~Game() {
	if (state != nullptr) {
		delete state;
		state = nullptr;
	}

	Mix_CloseAudio();
	Mix_Quit();

	if (renderer != nullptr) {
		SDL_DestroyRenderer(renderer);
		renderer = nullptr;
	}

	if (window != nullptr) {
		SDL_DestroyWindow(window);
		window = nullptr;
	}

	SDL_Quit();
}

SDL_Renderer* Game::GetRenderer() {
	return renderer;
}

State& Game::GetState() {
	return *state;
}

void Game::Run() {
	while (!state->QuitRequested()) {
		state->Update(0.0f);
		state->Render();

		SDL_RenderPresent(renderer);
		SDL_Delay(33);
	}
}