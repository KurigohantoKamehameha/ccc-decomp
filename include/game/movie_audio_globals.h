#ifndef GAME_MOVIE_AUDIO_GLOBALS_H
#define GAME_MOVIE_AUDIO_GLOBALS_H

#include "game/ref.h"

typedef struct MovieAudio MovieAudio;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(MovieAudio) g_MovieAudio;
extern int g_MovieAudioFirst;
extern int g_MovieAudioMissed;
extern REF(void) g_MovieAudioOutput[2];
extern int g_MovieAudioPlayed;
extern int g_MovieAudioThread;
extern int g_MovieAudioTicks;
#ifdef __cplusplus
}
#endif

#endif
