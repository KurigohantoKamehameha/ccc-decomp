#ifndef GAME_LEVEL_GLOBALS_H
#define GAME_LEVEL_GLOBALS_H

#include "game/field_file.h"
#include "game/sound_bank_list.h"

typedef struct LevelFile LevelFile;

#ifdef __cplusplus
extern "C" {
#endif
extern FieldPackList g_LevelEffects;
extern LevelFile *g_LevelFile;
extern unsigned char g_LevelRequested;
extern SoundBankList g_LevelSoundBanks;
#ifdef __cplusplus
}
#endif

#endif
