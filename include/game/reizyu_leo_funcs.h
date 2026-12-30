#ifndef GAME_REIZYU_LEO_FUNCS_H
#define GAME_REIZYU_LEO_FUNCS_H

#include "game/bool.h"

typedef struct ReizyuLeo ReizyuLeo;

#ifdef __cplusplus
extern "C" {
#endif
void ReizyuLeo_Close(ReizyuLeo *reizyuLeo);
void ReizyuLeo_Draw(ReizyuLeo *leo);
void ReizyuLeo_Dtor(ReizyuLeo *leo, int flags);
int ReizyuLeo_IsOpen(void);
int ReizyuLeo_LoadAssets(int reizyu);
void ReizyuLeo_Update(ReizyuLeo *leo);
#ifdef __cplusplus
bool ReizyuLeo_Open(void);
}
#endif

#endif
