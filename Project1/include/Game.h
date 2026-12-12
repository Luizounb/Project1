#ifndef GAME_H
#define GAME_H

#include <string>
#include <SDL3/SDL.h>

class State;

class Game {
public:
    ~Game();

    void Run();
    SDL_Renderer* GetRenderer();
    State& GetState();
    static Game& GetInstance();

private:
    Game(std::string title, int width, int height);

    static Game* instance;

    SDL_Window* window;
    SDL_Renderer* renderer;
    State* state;
};

#endif