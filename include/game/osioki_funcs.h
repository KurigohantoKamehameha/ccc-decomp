#ifndef GAME_OSIOKI_FUNCS_H
#define GAME_OSIOKI_FUNCS_H

#include "game/bool.h"
#include "game/screen_state.h"

typedef struct Osioki Osioki;
typedef struct OsiokiParams OsiokiParams;

#ifdef __cplusplus
extern "C" {
#endif
void Osioki_ApplyDamage(Osioki *osioki, int damage, int unused);
void Osioki_CallState(const void *state, Osioki *o);
void Osioki_Close(int unused, int unused2, int unused3, int unused4);
void Osioki_CreateEffect(Osioki *osioki, int kind, int unused);
void *Osioki_Ctor(Osioki *osioki, int k);
void Osioki_Damage(int damage);
void Osioki_DeleteEffect(Osioki *osioki);
void Osioki_Draw(Osioki *osioki);
void Osioki_Dtor(Osioki *osioki, int flags);
void Osioki_EndEffect(void);
void Osioki_Finish(int unused0, int unused1, int unused2, int unused3);
const char *Osioki_GetCharaCode(Osioki *osioki, int unused);
int Osioki_GetChoice(void);
int Osioki_GetHp(void);
int Osioki_GetModeDone(Osioki *osioki);
int Osioki_IsBusy(void);
int Osioki_IsDamageDone(void);
int Osioki_IsDamageMotionDone(Osioki *osioki);
int Osioki_IsHpMotionDone(Osioki *osioki);
int Osioki_IsModeDone(void);
int Osioki_IsMotionDone(void);
int Osioki_IsReady(void);
int Osioki_IsValidMode(int mode);
int Osioki_IsValidStage(int stage);
void Osioki_LoadAssets(Osioki *osioki);
void Osioki_LoadPack(Osioki *osioki);
void *Osioki_MakeDatPath(Osioki *osioki, int unused);
char *Osioki_MakePakPath(Osioki *osioki, int unused, unsigned char alternate);
void *Osioki_MakeTxbPath(Osioki *osioki, int unused);
void Osioki_PlayEffect(int kind);
void Osioki_PlayMotion12(Osioki *osioki);
void Osioki_PlayMotion14(Osioki *osioki);
void Osioki_ReleasePack(Osioki *osioki);
void Osioki_SetMode(int kind, int modeStep, int firstEffect, int secondEffect);
void Osioki_SetParam(void *state, const OsiokiParams *params);
void Osioki_SetPhase(ScreenState *screenState, int x);

void Osioki_ShowOneChoice(Osioki *osioki);
void Osioki_ShowTwoChoices(Osioki *osioki);
void Osioki_Start(void);
void Osioki_StartClose(Osioki *osioki);
void Osioki_StartMode(Osioki *osioki, int kind, int modeStep, int firstEffect, int secondEffect, int unused, int unused2);
void Osioki_StartMotion12(void);
void Osioki_StartMotion14(void);
void Osioki_StaticInit(void);
void Osioki_Unload(Osioki *screen);
void Osioki_Update(Osioki *osioki);
void Osioki_UpdateChoice(Osioki *osioki);
void Osioki_UpdateClose(Osioki *osioki);
void Osioki_UpdateMain(Osioki *osioki);
void Osioki_UpdateMode0(Osioki *osioki);
void Osioki_UpdateMode1(Osioki *osioki);
void Osioki_UpdateMode10(Osioki *osioki);
void Osioki_UpdateMode11(Osioki *osioki);
void Osioki_UpdateMode12(Osioki *osioki);
void Osioki_UpdateMode2(Osioki *osioki);
void Osioki_UpdateMode3(Osioki *osioki);
void Osioki_UpdateMode4(Osioki *screen);
void Osioki_UpdateMode9(Osioki *osioki);
void Osioki_UpdateOneChoice(Osioki *osioki);
void Osioki_UpdateOpen(Osioki *osioki);
void Osioki_UpdateTwoChoices(Osioki *osioki);
#ifdef __cplusplus
bool Osioki_IsState(ScreenState *state, ScreenStateFunc method);
bool Osioki_Open(int stage);
void Osioki_ShowLayouts(bool show);
void Osioki_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void Osioki_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
void Osioki_ToggleLayoutFlags(Osioki *osioki, bool show);
bool Osioki_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
