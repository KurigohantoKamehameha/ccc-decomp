#ifndef GAME_BATTLE_MEM_FUNCS_H
#define GAME_BATTLE_MEM_FUNCS_H

extern "C" {
void BattleMem_Free(void *arg0);
int BattleMem_Lock(void);
unsigned int BattleMem_New(unsigned int size, unsigned int align);
void BattleMem_StaticInit(void);
void BattleMem_Unlock(void);
}

#endif
