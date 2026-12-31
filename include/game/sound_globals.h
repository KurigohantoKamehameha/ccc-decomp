#ifndef GAME_SOUND_GLOBALS_H
#define GAME_SOUND_GLOBALS_H

#include "game/ref.h"
#include "game/atrac.h"
#include "game/sound.h"

typedef struct Sound Sound;

#ifdef __cplusplus
extern "C" {
#endif
extern SoundFade g_NextFades[];
extern Atrac g_NextStreams[];
extern int g_NextVoiceIds[];
extern REF(Sound) g_Sound;
extern unsigned char g_SoundChannelStarted[];
extern char Sound_vtable[];
#ifdef __cplusplus
}
#endif

#endif
