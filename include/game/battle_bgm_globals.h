#ifndef GAME_BATTLE_BGM_GLOBALS_H
#define GAME_BATTLE_BGM_GLOBALS_H

#include "game/ref.h"

typedef struct BattleBgmEntry BattleBgmEntry;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(BattleBgmEntry) g_BattleBgmTable;
extern unsigned int g_BattleBgmTableSize;
#ifdef __cplusplus
}
#endif

#endif
