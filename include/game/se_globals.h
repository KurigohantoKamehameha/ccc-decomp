#ifndef GAME_SE_GLOBALS_H
#define GAME_SE_GLOBALS_H

#include "game/ref.h"
#include "game/sound_effect.h"

typedef struct SeVoices SeVoices;

#ifdef __cplusplus
extern "C" {
#endif
extern SoundEffect g_SeTable[849];
extern REF(SeVoices) g_SeVoices;
#ifdef __cplusplus
}
#endif

#endif
