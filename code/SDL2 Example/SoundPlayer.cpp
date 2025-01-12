#include "SoundPlayer.h"
#include <iostream>

const int CHUNK_SIZE = 4096;

SoundPlayer::SoundPlayer()
{
	if (Mix_OpenAudio(MIX_DEFAULT_FREQUENCY, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, CHUNK_SIZE) == -1) {
		cout << "Audio mixer could not be created\n";
		cout << SDL_GetError() << "\n";

		throw runtime_error("Mixer canor start");
	}

	for (int i = 0; i < Sounds::TOTAL_SOUNDS; i++) {
		stringstream name;
		name << "assets/" << i << ".wav";

		Mix_Chunk* sound = Mix_LoadWAV(name.str().c_str());

		if (!sound) {
			cout << "Failed to load sound file: " << name.str() << "\n";
			soundfiles.push_back(nullptr); // Add a placeholder to maintain indices
		}
		else {
			soundfiles.push_back(sound);
		}

	}
}

SoundPlayer::~SoundPlayer()
{
	for (auto& sound : soundfiles) {
		Mix_FreeChunk(sound);
	}
}

void SoundPlayer::PlaySounds(Sounds sound) {

	if (sound < 0 || sound >= soundfiles.size()) {
		std::cerr << "Error: Attempted to access sound index " << sound << " out of range.\n";
		return;
	}
	Mix_PlayChannel(-1, soundfiles[sound], 0);


}

