#ifndef GAME_SG_FUNCS_H
#define GAME_SG_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct SgItem SgItem;
typedef struct Layout Layout;
typedef struct Osioki Osioki;
typedef struct Sg Sg;
typedef struct SgParams SgParams;

#ifdef __cplusplus
extern "C" {
#endif
void Sg_BuildRings(Sg *sg);
void Sg_CallState(const void *state, Sg *sg);
void Sg_Close(void);
int Sg_CountUnlocked(Sg *sg);
Addr Sg_Ctor(Sg *sg, unsigned int mode, unsigned int chara);
void Sg_DrawProfile(Sg *screen);
void Sg_Dtor(Sg *sg, int mode);
Addr Sg_FindEntryText(Addr sg, int row);
void Sg_Finish(Sg *sg);
void *Sg_GetAvailableEntry(Sg *menu, int row, int column);
char *Sg_GetCharaCode(Addr sg, int index);
char *Sg_GetCharaPakName(Sg *sg, int entry);
int Sg_GetEntryImage(Sg *sg, int index);
Layout *Sg_GetEntryLayout(Sg *sg, int kind);
void *Sg_GetEntryText(Addr sg, int row, int column);
int Sg_GetSelectedEntry(Sg *sg);
int Sg_GetSelectedUnlockedIndex(Sg *sg);
int Sg_GetServantImage(Sg *sg);
SgItem *Sg_GetUnlockedEntryLayout(Sg *state, int id);
int Sg_GetVoiceGroup(Addr unused, int kind);
int Sg_IsAllUnlocked(Sg *sg);
int Sg_IsDone(void);
unsigned char Sg_IsReady(void);
int Sg_IsUnlocked(Addr state, int id);
void Sg_LoadAssets(Sg *sg);
void Sg_LoadPack(Sg *sg);
void *Sg_MakeDatPath(Osioki *osioki, int unused);
void *Sg_MakeTxbPath(Osioki *osioki, int unused);
void Sg_PlayVoice(void *sg, int voice);
void Sg_PositionProfileIcons(Sg *sg);
void Sg_RefreshListParts(Sg *sg);
void Sg_RefreshUnlockedList(Sg *sg);
void Sg_ReleasePack(Sg *sg);
void Sg_RotateListBack(Sg *sg);
void Sg_RotateListForward(Sg *sg);
void Sg_SetParam(void *state, const SgParams *sgParams);
void Sg_SetPhase(ScreenState *screenState, int phase);
void Sg_SetupListParts(Sg *sg);
void Sg_Start(void);
void Sg_StaticInit(void);
void Sg_Unload(Sg *sg);
void Sg_Update(Sg *sg);
void Sg_UpdateClose(Sg *sg);
void Sg_UpdateMain(Sg *sg);
void Sg_UpdateOpen(Sg *menu);
void Sg_UpdateProfile(Sg *sg, int unused);
void Sg_UpdateSelect(Sg *sg, int unused);
#ifdef __cplusplus
bool Sg_IsState(ScreenState *state, ScreenStateFunc method);
bool Sg_LoadChara(Sg *sg, int id);
bool Sg_Open(int mode, int group);
void Sg_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void Sg_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool Sg_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
