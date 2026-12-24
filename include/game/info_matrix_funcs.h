#ifndef GAME_INFO_MATRIX_FUNCS_H
#define GAME_INFO_MATRIX_FUNCS_H

typedef struct InfoMatrix InfoMatrix;
typedef struct InfoMatrixParams InfoMatrixParams;
typedef struct InfoMatrixView InfoMatrixView;
typedef struct MenuGroupData MenuGroupData;
typedef struct MenuGroups MenuGroups;
typedef struct MethodPtr MethodPtr;
typedef struct Pos2 Pos2;
typedef struct Screen Screen;
typedef struct ScreenState ScreenState;
typedef struct ScreenStateRef ScreenStateRef;
typedef struct Surface Surface;

#ifdef __cplusplus
extern "C" {
#endif
void InfoMatrix_CallState(const void *f, void *o);
int InfoMatrix_CheckRule(MenuGroupData *data, int id, int selection);
void InfoMatrix_Close(void);
void InfoMatrix_Dispose(InfoMatrix *matrix, unsigned int param_2);
void InfoMatrix_Draw(void *s);
void InfoMatrix_DrawHeader(void *s, const char *t0, const char *t1, const char *n0, const char *n1);
int InfoMatrix_Get(void);
unsigned int InfoMatrix_GetCharaName(InfoMatrix *matrix, int param_2);
void InfoMatrix_GetCharaTexture(InfoMatrix *infoMatrix, int i, int *out);
int InfoMatrix_GetCurrentText(void *sArg);
int InfoMatrix_GetEntryState(signed char *matrix, int sub);
int InfoMatrix_GetFirstLevel(void);
int InfoMatrix_GetIconState(int id);
int InfoMatrix_GetIdEntryState(InfoMatrix *matrix, int id, int sub);
int InfoMatrix_GetLevel(int id);
int InfoMatrix_GetRules(int p0);
int InfoMatrix_GetRulesById(int arg0);
int InfoMatrix_GetRulesId(InfoMatrix *infoMatrix, int p1);
char *InfoMatrix_GetText(InfoMatrix *matrix, int i, int n, int m);
unsigned int InfoMatrix_HasAnyGroup(unsigned int groups, unsigned int index);
void *InfoMatrix_Init(InfoMatrix *matrix, int openedFromGame, int arg2);
void InfoMatrix_InitGroups(MenuGroups *groups, int id, const MenuGroupData *data);
unsigned int InfoMatrix_IsCharaKnown(InfoMatrix *infoMatrix, unsigned int param_2);
void InfoMatrix_LoadAssets(InfoMatrix *menu);
void InfoMatrix_LoadPack(InfoMatrix *matrix);
void InfoMatrix_PlayPanelMotion(InfoMatrix *matrix, int step);
int InfoMatrix_ReleasePack(InfoMatrix *matrix);
void InfoMatrix_SelectChara(InfoMatrix *matrix, void *id);
void InfoMatrix_SetParam(void *state, const InfoMatrixParams *infoMatrixParams);
void InfoMatrix_SetPhase(ScreenState *screenState, int x);
void InfoMatrix_SetTabImages(InfoMatrix *matrix);
int InfoMatrix_StateRefEquals(void *arg0, const MethodPtr *methodPtr);
void InfoMatrix_StaticInit(void);
void InfoMatrix_Unload(InfoMatrix *matrix);
void InfoMatrix_Update(InfoMatrixView *s);
void InfoMatrix_UpdateCharaPanel(InfoMatrix *matrix);
int InfoMatrix_UpdateClose(InfoMatrix *matrix);
void InfoMatrix_UpdateDetail(InfoMatrixView *matrix);
int InfoMatrix_UpdateLevel(InfoMatrix *matrix);
void InfoMatrix_UpdateList(Screen *screen);
void InfoMatrix_UpdateMain(InfoMatrix *matrix);
void InfoMatrix_UpdateOpen(InfoMatrixView *matrix);
void InfoMatrix_UpdatePulse(void *oArg);
#ifdef __cplusplus
void InfoMatrix_DrawEntry(void *s, const char *text1, const char *text2, const char *part1, const char *part2, const char *part3, const Pos2 &off1, const Pos2 &off2, const Pos2 &off3, int unused, Surface *surf, bool icon, bool sel);
bool InfoMatrix_GetNameImage(int a, int i, int *part, int *w);
void InfoMatrix_GetTabNames(void *groups, int idx, int kind, char **n0, bool *b0, char **n1, bool *b1, char **n2, bool *b2);
bool InfoMatrix_IsState(void *s, MethodPtr v);
bool InfoMatrix_Open(int a, int b);
void InfoMatrix_SetState(ScreenState *screenState, MethodPtr v, bool b);
void InfoMatrix_SetStateRef(ScreenStateRef *screenStateRef, const MethodPtr *methodPtr, bool force);
}
#endif

#endif
