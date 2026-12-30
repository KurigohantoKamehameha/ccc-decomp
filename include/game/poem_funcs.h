#ifndef GAME_POEM_FUNCS_H
#define GAME_POEM_FUNCS_H

#include "game/bool.h"

typedef struct Poem Poem;
typedef struct PoemTask PoemTask;
typedef struct Vec2W Vec2W;

#ifdef __cplusplus
extern "C" {
#endif
void Poem_Close(void);
int Poem_Ctor(int param_1, unsigned int param_2);
void Poem_Detach(void);
void Poem_Draw(int poem);
void Poem_Dtor(Poem *s, unsigned int flags);
void Poem_GetLightPos(Vec2W *out, int poem);
void Poem_GetPartPos(Vec2W *out, Poem *o, int name);
int Poem_GetTextId(Poem *poem);
void Poem_InitGlobal(void);
int Poem_IsDone(void);
int Poem_IsOpen(void);
void Poem_LoadAssets(Poem *o);
void Poem_LoadAssets2(PoemTask *poemTask);
void *Poem_MakeDatPath(Poem *p0);
void *Poem_MakeMobPath(Poem *p0);
void *Poem_MakeTxbPath(Poem *p0);
void Poem_Start(int kind);
void Poem_Unload(Poem *poem);
void Poem_Update(Poem *o);
void Poem_UpdateLight(Poem *o);
#ifdef __cplusplus
bool Poem_Open(void);
}
#endif

#endif
