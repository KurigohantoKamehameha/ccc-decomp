#ifndef GAME_EFFECT_SYSTEM_FUNCS_H
#define GAME_EFFECT_SYSTEM_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Effect Effect;

#ifdef __cplusplus
extern "C" {
#endif
int EffectSystem_AddPack(Addr data, int b1, int tagged);
void EffectSystem_Close(void);
void EffectSystem_CloseBattle(void);
Effect *EffectSystem_Create(Addr id, int tagged);
Addr EffectSystem_CreateByName(void *name, int tagged);
void *EffectSystem_CreateWithCallback(unsigned int id, int tagged, unsigned char *callback);
void EffectSystem_DrawBack(void);
void EffectSystem_DrawFront(void);
void EffectSystem_DrawOverlay(void);
char *EffectSystem_Init(int arg0, int arg1);
void EffectSystem_InitStub(void);
int EffectSystem_IsAlive(Addr effect);
int EffectSystem_IsBattle(void);
int EffectSystem_IsFieldOpen(void);
int EffectSystem_IsOpen(void);
int EffectSystem_IsPaused(void);
void EffectSystem_Open(void);
void EffectSystem_OpenBattle(Addr arg0);
void EffectSystem_PrepareModels(void);
void EffectSystem_RemovePack(Addr pack);
void EffectSystem_ResetEffects(void);
void EffectSystem_SetFlag10(int enabled);
void EffectSystem_SetPaused(int paused);
void EffectSystem_SetWorkBuffer(Addr buffer);
void EffectSystem_Update(float dt);
#ifdef __cplusplus
}
#endif

#endif
