#ifndef GAME_OSIOKI_FUNCS_H
#define GAME_OSIOKI_FUNCS_H

#include "game/bool.h"
#include "game/screen_state.h"

typedef struct Osioki Osioki;
typedef struct OsiokiProperty OsiokiProperty;
typedef struct OsiokiScreen OsiokiScreen;
typedef struct OsiokiValue OsiokiValue;
typedef struct Screen Screen;
typedef struct SelectionScreen SelectionScreen;

#ifdef __cplusplus
extern "C" {
#endif
void Osioki_ApplyDamage(Osioki *osioki, int n, int arg2);
void Osioki_CallState(const void *f, void *o);
void Osioki_Close(int arg0, int arg1, int arg2, int arg3);
void Osioki_CreateEffect(Osioki *osioki, int kind, int arg2);
void *Osioki_Ctor(void *oArg, int k);
void Osioki_Damage(int p0);
void Osioki_DeleteEffect(Osioki *osioki);
void Osioki_Draw(Osioki *osioki);
void Osioki_Dtor(Osioki *osioki, int f);
void Osioki_EndEffect(void);
void Osioki_Finish(int a, int b, int c, int d);
const char *Osioki_GetCharaCode(Osioki *osioki, int arg1);
int Osioki_GetChoice(void);
int Osioki_GetHp(void);
int Osioki_GetModeDone(void *sArg);
int Osioki_IsBusy(void);
int Osioki_IsDamageDone(void);
int Osioki_IsDamageMotionDone(Osioki *osioki);
int Osioki_IsHpMotionDone(Osioki *osioki);
int Osioki_IsModeDone(void);
int Osioki_IsMotionDone(void);
int Osioki_IsReady(void);
int Osioki_IsValidMode(int p0);
int Osioki_IsValidStage(int k);
void Osioki_LoadAssets(Osioki *osioki);
void Osioki_LoadPack(Osioki *osioki);
void *Osioki_MakeDatPath(Osioki *osioki, int arg1);
char *Osioki_MakePakPath(Osioki *osioki, int unused, unsigned char alternate);
void *Osioki_MakeTxbPath(Osioki *osioki, int arg1);
void Osioki_PlayEffect(int kind);
void Osioki_PlayMotion12(Osioki *osioki);
void Osioki_PlayMotion14(Osioki *osioki);
void Osioki_ReleasePack(Osioki *osioki);
void Osioki_SetMode(int kind, int p1, int p2, int p3);
void Osioki_SetParam(OsiokiProperty *osiokiProperty, const OsiokiValue *osiokiValue);
void Osioki_SetPhase(ScreenState *screenState, int x);

void Osioki_ShowOneChoice(Osioki *osioki);
void Osioki_ShowTwoChoices(Osioki *osioki);
void Osioki_Start(void);
void Osioki_StartClose(Osioki *osioki);
void Osioki_StartMode(Osioki *osioki, int kind, int modeStep, int b, int c, int arg5, int arg6);
void Osioki_StartMotion12(void);
void Osioki_StartMotion14(void);
void Osioki_StaticInit(void);
void Osioki_Unload(Osioki *screen);
void Osioki_Update(Osioki *osioki);
void Osioki_UpdateChoice(Osioki *osioki);
void Osioki_UpdateClose(Osioki *osioki);
void Osioki_UpdateMain(Osioki *menu);
void Osioki_UpdateMode0(OsiokiScreen *screen);
void Osioki_UpdateMode1(OsiokiScreen *screen);
void Osioki_UpdateMode10(OsiokiScreen *screen);
void Osioki_UpdateMode11(Osioki *osioki);
void Osioki_UpdateMode12(OsiokiScreen *screen);
void Osioki_UpdateMode2(OsiokiScreen *screen);
void Osioki_UpdateMode3(OsiokiScreen *screen);
void Osioki_UpdateMode4(Osioki *screen);
void Osioki_UpdateMode9(OsiokiScreen *screen);
void Osioki_UpdateOneChoice(Screen *screen);
void Osioki_UpdateOpen(Osioki *osioki);
void Osioki_UpdateTwoChoices(SelectionScreen *screen);
#ifdef __cplusplus
bool Osioki_IsState(ScreenState *state, ScreenStateFunc method);
bool Osioki_Open(int a);
void Osioki_ShowLayouts(bool show);
void Osioki_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void Osioki_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
void Osioki_ToggleLayoutFlags(Osioki *osioki, bool show);
bool Osioki_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
