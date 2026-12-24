#ifndef GAME_SG_FUNCS_H
#define GAME_SG_FUNCS_H

typedef struct Item Item;
typedef struct Layout Layout;
typedef struct MethodPtr MethodPtr;
typedef struct Osioki Osioki;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;
typedef struct Sg Sg;
typedef struct SgParams SgParams;
typedef struct SgView SgView;

#ifdef __cplusplus
extern "C" {
#endif
void Sg_BuildRings(Sg *sg);
void Sg_CallState(const void *f, Sg *sg);
void Sg_Close(void);
int Sg_CountUnlocked(Sg *state);
void Sg_DrawProfile(SgView *screen);
void Sg_Dtor(Sg *sg, int f);
int Sg_FindEntryText(int p0, int p1);
void Sg_Finish(Sg *sg);
void *Sg_GetAvailableEntry(Sg *menu, int row, int column, int arg3);
char *Sg_GetCharaCode(int a, int k, int c, int d);
char *Sg_GetCharaPakName(Sg *menu, int entry);
int Sg_GetEntryImage(Sg *sg, int k, int c, int d);
Layout *Sg_GetEntryLayout(Sg *screen, int kind);
void *Sg_GetEntryText(int sg, int row, int column, int d);
int Sg_GetSelectedEntry(Sg *sg);
int Sg_GetSelectedUnlockedIndex(Sg *sg);
int Sg_GetServantImage(Sg *sg);
Item *Sg_GetUnlockedEntryLayout(Sg *state, int id, int arg2, int arg3);
int Sg_GetVoiceGroup(int unused, int kind);
int Sg_IsAllUnlocked(Sg *sg);
int Sg_IsDone(void);
unsigned char Sg_IsReady(void);
int Sg_IsUnlocked(int state, int id, int c, int d);
void Sg_LoadAssets(Sg *menu);
void Sg_LoadPack(Sg *sg);
void *Sg_MakeDatPath(Osioki *osioki, int arg1);
void *Sg_MakeTxbPath(Osioki *osioki, int arg1);
void Sg_PlayVoice(void *sg, int voice);
void Sg_PositionProfileIcons(Sg *panel);
void Sg_RefreshListParts(Sg *sg);
void Sg_RefreshUnlockedList(Sg *screen);
int Sg_ReleasePack(Sg *sg);
void Sg_RotateListBack(Sg *sg);
void Sg_RotateListForward(Sg *sg);
void Sg_SetParam(void *state, const SgParams *sgParams);
void Sg_SetPhase(ScreenState *screenState, int x);
void Sg_SetupListParts(Sg *sg);
void Sg_Start(void);
int Sg_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void Sg_StaticInit(void);
void Sg_Unload(Sg *sg);
void Sg_Update(Sg *sg);
void Sg_UpdateClose(void *oArg);
void Sg_UpdateMain(Sg *sg);
void Sg_UpdateOpen(SgView *menu);
void Sg_UpdateProfile(Sg *sg, int arg1);
void Sg_UpdateSelect(Sg *menu, int arg1);
#ifdef __cplusplus
bool Sg_IsState(int *s, MethodPtr v);
bool Sg_LoadChara(Sg *sg, int id);
bool Sg_Open(int a, int b);
void Sg_SetState(ScreenState *screenState, MethodPtr v, bool b);
void Sg_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
