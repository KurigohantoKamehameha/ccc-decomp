#ifndef GAME_SG_DIR_FUNCS_H
#define GAME_SG_DIR_FUNCS_H

struct MethodPtr;
struct ScreenState;
struct ScreenStateRef;
struct SgDir;

extern "C" {
void SgDir_CallState(const SgDir *sgDir, SgDir *sgDir2);
void SgDir_Close(void);
SgDir *SgDir_Ctor(SgDir *menu, int selection);
void SgDir_Draw(SgDir *dir);
void SgDir_Dtor(SgDir *dir, int f);
void SgDir_Finish(SgDir *dir);
int SgDir_IsDone(void);
void SgDir_LoadAssets(SgDir *dir);
bool SgDir_Open(int selection);
void SgDir_SetPhase(ScreenState *screenState, int x);
void SgDir_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
int SgDir_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void SgDir_StaticInit(void);
int SgDir_Unload(SgDir *dir);
void SgDir_Update(SgDir *dir);
void SgDir_UpdateClose(SgDir *dir);
void SgDir_UpdateMain(void);
void SgDir_UpdateOpen(SgDir *menu);
}

#endif
