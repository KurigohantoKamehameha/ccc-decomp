#ifndef GAME_INFO_MATRIX_FUNCS_H
#define GAME_INFO_MATRIX_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"
#include "game/bool.h"
#include "game/screen_state.h"

typedef struct InfoMatrix InfoMatrix;
typedef struct InfoMatrixParams InfoMatrixParams;
typedef struct MenuGroupData MenuGroupData;
typedef struct MenuGroups MenuGroups;
typedef struct Pos2 Pos2;
typedef struct Surface Surface;

#ifdef __cplusplus
extern "C" {
#endif
void InfoMatrix_CallState(const void *state, void *matrix);
int InfoMatrix_CheckRule(MenuGroupData *data, int id, Addr selection);
void InfoMatrix_Close(void);
void InfoMatrix_Dispose(InfoMatrix *matrix, unsigned int mode);
void InfoMatrix_Draw(InfoMatrix *matrix);
void InfoMatrix_DrawHeader(InfoMatrix *matrix, const char *title, const char *text, const char *titlePart, const char *textPart);
void InfoMatrix_Finish(InfoMatrix *matrix);
Addr InfoMatrix_Get(void);
UAddr InfoMatrix_GetCharaName(InfoMatrix *matrix, int chara);
void InfoMatrix_GetCharaTexture(InfoMatrix *infoMatrix, int index, int *out);
Addr InfoMatrix_GetCurrentText(InfoMatrix *infoMatrix);
int InfoMatrix_GetEntryState(InfoMatrix *matrix, int entry);
int InfoMatrix_GetFirstLevel(void);
int InfoMatrix_GetIconState(int id);
int InfoMatrix_GetIdEntryState(InfoMatrix *matrix, int id, int sub);
int InfoMatrix_GetLevel(int id);
Addr InfoMatrix_GetRules(Addr index);
Addr InfoMatrix_GetRulesById(int id);
Addr InfoMatrix_GetRulesId(InfoMatrix *infoMatrix, Addr id);
char *InfoMatrix_GetText(InfoMatrix *matrix, int chara, int tab, int slot);
unsigned int InfoMatrix_HasAnyGroup(UAddr groups, unsigned int index);
InfoMatrix *InfoMatrix_Init(InfoMatrix *matrix, int openedFromGame, int startChara);
void InfoMatrix_InitGroups(MenuGroups *groups, Addr id, const MenuGroupData *data);
unsigned int InfoMatrix_IsCharaKnown(InfoMatrix *matrix, UAddr chara);
void InfoMatrix_LoadAssets(InfoMatrix *matrix);
void InfoMatrix_LoadPack(InfoMatrix *matrix);
void InfoMatrix_PlayPanelMotion(InfoMatrix *matrix, int motion);
void InfoMatrix_ReleasePack(InfoMatrix *matrix);
void InfoMatrix_SelectChara(InfoMatrix *matrix, void *id);
void InfoMatrix_SetParam(void *state, const InfoMatrixParams *infoMatrixParams);
void InfoMatrix_SetPhase(ScreenState *screenState, int x);
void InfoMatrix_SetTabImages(InfoMatrix *matrix);
void InfoMatrix_StaticInit(void);
void InfoMatrix_Unload(InfoMatrix *matrix);
void InfoMatrix_Update(InfoMatrix *s);
void InfoMatrix_UpdateCharaPanel(InfoMatrix *matrix);
void InfoMatrix_UpdateClose(InfoMatrix *matrix);
void InfoMatrix_UpdateDetail(InfoMatrix *matrix);
int InfoMatrix_UpdateLevel(InfoMatrix *matrix);
void InfoMatrix_UpdateList(InfoMatrix *screen);
void InfoMatrix_UpdateMain(InfoMatrix *matrix);
void InfoMatrix_UpdateOpen(InfoMatrix *matrix);
void InfoMatrix_UpdatePulse(void *groupsArg);
#ifdef __cplusplus
void InfoMatrix_DrawEntry(InfoMatrix *matrix, const char *text1, const char *text2, const char *part1, const char *part2, const char *part3, const Pos2 &offset1, const Pos2 &offset2, const Pos2 &offset3, int unused, Surface *surf, bool icon, bool selected);
bool InfoMatrix_GetNameImage(Addr a, int i, int *part, int *w);
void InfoMatrix_GetTabNames(void *groups, int chara, int kind, char **name0, bool *lit0, char **name1, bool *lit1, char **name2, bool *lit2);
bool InfoMatrix_IsState(ScreenState *state, ScreenStateFunc method);
bool InfoMatrix_Open(int mode, int chara);
void InfoMatrix_SetState(ScreenState *state, ScreenStateFunc method, bool force);
void InfoMatrix_SetStateRef(ScreenState *state, const ScreenStateFunc *method, bool force);
bool InfoMatrix_StateRefEquals(const ScreenState *state, const ScreenStateFunc *method);
}
#endif

#endif
