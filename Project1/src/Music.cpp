#include "Music.h"
#include <iostream>

Music::Music() : music(nullptr) {

}

Music::Music(std::string file) : music(nullptr) {
	Open(file);
}

Music::~Music() {
	Stop(0);
	if (music != nullptr) {
		Mix_FreeMusic(music);
		music = nullptr;
	}
}