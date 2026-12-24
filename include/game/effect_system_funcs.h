#ifndef GAME_EFFECT_SYSTEM_FUNCS_H
#define GAME_EFFECT_SYSTEM_FUNCS_H

typedef struct Effect Effect;

#ifdef __cplusplus
extern "C" {
#endif
int EffectSystem_AddPack(int p0, int p1, int p2);
void EffectSystem_Close(void);
void EffectSystem_CloseBattle(void);
Effect *EffectSystem_Create(int p0, int p1);
int EffectSystem_CreateByName(void *p, int z);
void *EffectSystem_CreateWithCallback(unsigned int param_1, int param_2, unsigned char *param_3);
void EffectSystem_DrawBack(void);
void EffectSystem_DrawFront(void);
void EffectSystem_DrawOverlay(void);
char *EffectSystem_Init(int arg0, int arg1);
void EffectSystem_InitStub(void);
int EffectSystem_IsAlive(int effect);
int EffectSystem_IsBattle(void);
int EffectSystem_IsFieldOpen(void);
int EffectSystem_IsOpen(void);
int EffectSystem_IsPaused(void);
void EffectSystem_Open(void);
void EffectSystem_OpenBattle(int arg0);
void EffectSystem_PrepareModels(void);
void EffectSystem_RemovePack(int p0);
void EffectSystem_ResetEffects(void);
void EffectSystem_SetFlag10(int p0);
void EffectSystem_SetPaused(int p0);
void EffectSystem_SetWorkBuffer(int arg0);
void EffectSystem_Update(float arg0);
#ifdef __cplusplus
}
#endif

#endif
