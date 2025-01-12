#pragma once
#include <SDL_mixer.h>
#include <sstream>
#include <vector>

using namespace std;

enum Sounds {
	FIRED = 0,
	EXPLOSION,
	HIT,
	TOTAL_SOUNDS

};

class SoundPlayer
{
public:

	SoundPlayer();

	virtual ~SoundPlayer();

	void PlaySounds(Sounds sound);

private:

	vector<Mix_Chunk*> soundfiles;
};

