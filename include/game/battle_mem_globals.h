#ifndef GAME_BATTLE_MEM_GLOBALS_H
#define GAME_BATTLE_MEM_GLOBALS_H

#include "game/ref.h"
#include "game/battle_mem.h"

#ifdef __cplusplus
extern "C" {
#endif
extern BattleMem g_BattleMem;
extern REF(void) g_BattleMemBase;
extern int g_BattleMemSize;
#ifdef __cplusplus
}
#endif

#endif
