#ifndef GAME_SE_VOICE_GLOBALS_H
#define GAME_SE_VOICE_GLOBALS_H

#include "game/ref.h"

#ifdef __cplusplus
extern "C" {
#endif
extern REF(void) g_SeVoiceBuffers[2];
extern unsigned char g_SeVoiceThreadRunning;
#ifdef __cplusplus
}
#endif

#endif
