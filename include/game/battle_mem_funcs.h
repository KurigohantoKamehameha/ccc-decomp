#ifndef GAME_BATTLE_MEM_FUNCS_H
#define GAME_BATTLE_MEM_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void BattleMem_Free(void *block);
int BattleMem_Lock(void);
UAddr BattleMem_New(unsigned int size, unsigned int align);
void BattleMem_StaticInit(void);
void BattleMem_Unlock(void);
#ifdef __cplusplus
}
#endif

#endif
