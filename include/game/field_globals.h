#ifndef GAME_FIELD_GLOBALS_H
#define GAME_FIELD_GLOBALS_H

#include "game/field_file.h"
#include "game/sound_bank_list.h"

typedef struct FieldFileList FieldFileList;

#ifdef __cplusplus
extern "C" {
#endif
extern int g_FieldDirList;
extern FieldFileList *g_FieldFileList;
extern int g_FieldParamTable;
extern unsigned char g_FieldSkipNext;
extern FieldPackList g_ResidentEffects;
extern void *g_ResidentFile;
extern unsigned char g_ResidentRequested;
extern SoundBankList g_ResidentSoundBanks;
extern char g_LevelPakName[0x40];
#ifdef __cplusplus
}
#endif

#endif
