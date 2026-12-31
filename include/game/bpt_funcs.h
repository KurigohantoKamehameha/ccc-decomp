#ifndef GAME_BPT_FUNCS_H
#define GAME_BPT_FUNCS_H

#include "game/addr.h"

typedef struct Bpt Bpt;

#ifdef __cplusplus
extern "C" {
#endif
void Bpt_Create(void);
void *Bpt_Ctor(Bpt *bpt);
void Bpt_Delete(void);
void Bpt_Disable(void);
void Bpt_Draw(Bpt *bpt);
void Bpt_Dtor(Bpt *bpt, int flags);
void Bpt_Init(Bpt *bpt);
void Bpt_Close(void);
void Bpt_Open(int text, int icon);
void Bpt_Reset(Bpt *bpt);
void Bpt_Start(Bpt *bpt, UAddr text, unsigned int icon, int unused);
void Bpt_StartClose(Bpt *bpt);
void Bpt_Update(Bpt *bpt);
#ifdef __cplusplus
}
#endif

#endif
