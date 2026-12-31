#ifndef GAME_BACKLOG_FUNCS_H
#define GAME_BACKLOG_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Backlog Backlog;

#ifdef __cplusplus
extern "C" {
#endif
void Backlog_Add(int text, int voice, int kind);
int Backlog_AddBreak(Backlog *p0, int p1);
void Backlog_AddLine(Backlog *backlog, int text, int voice, int kind);
void Backlog_Clear(void);
void Backlog_ClearCurrent(void);
void Backlog_ClearFlag(Backlog *s);
void Backlog_ClearLines(Backlog *s);
void Backlog_Create(void);
Backlog *Backlog_Ctor(Backlog *o);
void Backlog_Destroy(void);
void Backlog_DestroyInstance(void);
void Backlog_DestroyInstanceTrap(void);
void Backlog_Draw(Backlog *o);
void Backlog_Dtor(Addr param_1, unsigned int param_2);
void Backlog_EndBlock(int a);
Addr Backlog_Get(void);
int Backlog_IsOpen(void);
int Backlog_IsShown(Addr unused);
void Backlog_LoadMob(Backlog *backlog);
void Backlog_Open(Backlog *s);
void Backlog_OpenCurrent(void);
int Backlog_Push(Backlog *o, Addr a, int b);
void Backlog_SetBuffer(Backlog *p0, Addr log);
void Backlog_SetCurrentBuffer(int a);
void Backlog_Update(Backlog *s);
#ifdef __cplusplus
bool Backlog_CreateInstance(void);
}
#endif

#endif
