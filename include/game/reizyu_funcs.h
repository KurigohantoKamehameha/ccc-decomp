#ifndef GAME_REIZYU_FUNCS_H
#define GAME_REIZYU_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Reizyu Reizyu;

#ifdef __cplusplus
extern "C" {
#endif
void Reizyu_Close(Reizyu *reizyu);
void Reizyu_Draw(Reizyu *reizyu);
void Reizyu_Dtor(Reizyu *reizyu, int flags);
Addr Reizyu_IsOpen(void);
unsigned int *Reizyu_LoadAssets(Reizyu *reizyu, int kind);
void Reizyu_Update(Reizyu *reizyu);
#ifdef __cplusplus
bool Reizyu_Open(int kind);
}
#endif

#endif
