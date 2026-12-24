#ifndef GAME_SVT_SELECT_FUNCS_H
#define GAME_SVT_SELECT_FUNCS_H

struct MethodPtr;
struct ScreenState;
struct ScreenStateRef;
struct SvtSelect;
struct SvtSelectParams;

extern "C" {
void SvtSelect_CallState(const SvtSelect *svtSelect, SvtSelect *svtSelect2);
void SvtSelect_Close(void);
SvtSelect *SvtSelect_Ctor(SvtSelect *select);
void SvtSelect_Draw(SvtSelect *dialog);
void SvtSelect_Dtor(SvtSelect *select, unsigned int flags);
void SvtSelect_Finish(SvtSelect *select);
int SvtSelect_IsDone(void);
void SvtSelect_LoadAssets(SvtSelect *menu);
bool SvtSelect_Open(void);
void SvtSelect_SetParam(void *state, const SvtSelectParams *svtSelectParams);
void SvtSelect_SetPhase(ScreenState *screenState, int x);
void SvtSelect_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
int SvtSelect_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void SvtSelect_StaticInit(void);
void SvtSelect_Unload(int arg0);
void SvtSelect_Update(SvtSelect *select);
void SvtSelect_UpdateClose(void *sArg);
void SvtSelect_UpdateMain(SvtSelect *svtSelect);
void SvtSelect_UpdateOpen(SvtSelect *svtSelect);
}

#endif
