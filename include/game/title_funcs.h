#ifndef GAME_TITLE_FUNCS_H
#define GAME_TITLE_FUNCS_H

typedef struct State State;
typedef struct Title Title;

#ifdef __cplusplus
extern "C" {
#endif
void Title_CheckInstall(Title *title);
void Title_Close(void);
void Title_CreateMobs(Title *title);
State *Title_Ctor(State *state);
void Title_DeleteEffects(Title *title);
void Title_Draw(Title *title);
void Title_DrawFade(Title *fade);
void Title_DrawPressStart(Title *title);
void Title_Dtor(Title *title, int f);
int Title_GetResult(void);
int Title_IsDone(void);
void Title_LoadAssets(void);
void Title_PlayCursorMotion(Title *title, int a, int b);
void Title_ReleasePack(void);
void Title_RequestPack(void);
void Title_StartFade(Title *title, int fadeFrom, int fadeTo, int fadeFrames);
void Title_Update(void *titleArg);
void Title_UpdateLoadSave(Title *shop);
void Title_UpdateMenu(void *titleArg);
#ifdef __cplusplus
}
#endif

#endif
