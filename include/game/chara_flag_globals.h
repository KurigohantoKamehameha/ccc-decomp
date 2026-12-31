#ifndef GAME_CHARA_FLAG_GLOBALS_H
#define GAME_CHARA_FLAG_GLOBALS_H

#include "game/ref.h"

typedef struct CharaFlagEntry CharaFlagEntry;

#ifdef __cplusplus
extern "C" {
#endif
extern unsigned int g_CharaFlagCount;
extern REF(CharaFlagEntry) g_CharaFlagTbl;
#ifdef __cplusplus
}
#endif

#endif
