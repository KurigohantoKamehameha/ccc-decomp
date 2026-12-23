#include "game/movie_audio.h"

extern "C" int D_08AEFDC0;
extern "C" int D_08AEFDC4;
extern "C" int MovieAudio_Reset(MovieAudio* p0){ D_08AEFDC0 = 0; D_08AEFDC4 = 0; p0->writeIndex = 0; p0->readIndex = 0; p0->filledCount = 0; return 0; }
