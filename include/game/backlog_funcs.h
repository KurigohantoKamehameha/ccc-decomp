#ifndef GAME_BACKLOG_FUNCS_H
#define GAME_BACKLOG_FUNCS_H

struct Backlog;

extern "C" {
void Backlog_Add(int p0, int p1, int p2);
int Backlog_AddBreak(Backlog *p0, int p1);
void Backlog_AddLine(void *arg0, int arg1, int arg2, int arg3);
void Backlog_Clear(void);
void Backlog_ClearCurrent(void);
void Backlog_ClearFlag(Backlog *s);
void Backlog_ClearLines(Backlog *s);
void Backlog_Create(int a, int b, int c, int d);
bool Backlog_CreateInstance(int arg0, int arg1, int arg2, int arg3);
Backlog *Backlog_Ctor(Backlog *o);
void Backlog_Destroy(int a, int b, int c, int d);
void Backlog_DestroyInstance(int arg0, int arg1, int arg2, int arg3);
void Backlog_DestroyInstanceTrap(void);
void Backlog_Draw(Backlog *o);
void Backlog_EndBlock(int a, int b, int c, int d);
int Backlog_Get(void);
int Backlog_IsOpen(void);
int Backlog_IsShown(int arg0);
void Backlog_LoadMob(Backlog *o);
void Backlog_Open(Backlog *s);
void Backlog_OpenCurrent(void);
void Backlog_Push(Backlog *o, int a, int b);
void Backlog_SetBuffer(Backlog *p0, int p1);
void Backlog_SetCurrentBuffer(int a, int b, int c, int d);
void Backlog_Update(Backlog *s);
}

#endif
