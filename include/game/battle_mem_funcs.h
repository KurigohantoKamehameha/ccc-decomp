#ifndef GAME_BATTLE_MEM_FUNCS_H
#define GAME_BATTLE_MEM_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void BattleMem_Free(void *block);
int BattleMem_Lock(void);
unsigned int BattleMem_New(unsigned int size, unsigned int align);
void BattleMem_StaticInit(void);
void BattleMem_Unlock(void);
#ifdef __cplusplus
}
#endif

#endif
