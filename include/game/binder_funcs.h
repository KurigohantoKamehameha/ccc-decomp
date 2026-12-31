#ifndef GAME_BINDER_FUNCS_H
#define GAME_BINDER_FUNCS_H

#include "game/addr.h"

typedef struct Binder Binder;

#ifdef __cplusplus
extern "C" {
#endif
void Binder_CheckErrorKind(void);
int Binder_CheckLoader(void);
void Binder_FallBackToDisc(void);
Binder *Binder_Get(void);
int Binder_GetFileSize(Addr a, Addr b);
void Binder_Init(void);
void Binder_InitGlobal(void);
int Binder_IsDiscReady(void);
int Binder_IsSwitching(void);
int Binder_LoadFile(void *x, Addr a, long long b, long long c, Addr d, long long e);
void Binder_RequestSwitch(unsigned char flag);
int Binder_Unbind(void);
void Binder_UpdateSwitch(void);
void Binder_UseSavedData(unsigned char x);
void Binder_WaitSwitch(void);
#ifdef __cplusplus
}
#endif

#endif
