#ifndef GAME_SVT_SELECT_FUNCS_H
#define GAME_SVT_SELECT_FUNCS_H

typedef struct MethodPtr MethodPtr;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;
typedef struct SvtSelect SvtSelect;
typedef struct SvtSelectParams SvtSelectParams;

#ifdef __cplusplus
extern "C" {
#endif
void SvtSelect_CallState(const SvtSelect *svtSelect, SvtSelect *svtSelect2);
void SvtSelect_Close(void);
SvtSelect *SvtSelect_Ctor(SvtSelect *select);
void SvtSelect_Draw(SvtSelect *dialog);
void SvtSelect_Dtor(SvtSelect *select, unsigned int flags);
void SvtSelect_Finish(SvtSelect *select);
int SvtSelect_IsDone(void);
void SvtSelect_LoadAssets(SvtSelect *menu);
void SvtSelect_SetParam(void *state, const SvtSelectParams *svtSelectParams);
void SvtSelect_SetPhase(ScreenState *screenState, int x);
int SvtSelect_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void SvtSelect_StaticInit(void);
void SvtSelect_Unload(int arg0);
void SvtSelect_Update(SvtSelect *select);
void SvtSelect_UpdateClose(void *sArg);
void SvtSelect_UpdateMain(SvtSelect *svtSelect);
void SvtSelect_UpdateOpen(SvtSelect *svtSelect);
#ifdef __cplusplus
bool SvtSelect_IsState(ScreenState *screenState, MethodPtr v);
bool SvtSelect_Open(void);
void SvtSelect_SetState(void *s, MethodPtr v, bool b);
void SvtSelect_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
