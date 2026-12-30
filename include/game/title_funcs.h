#ifndef GAME_TITLE_FUNCS_H
#define GAME_TITLE_FUNCS_H

typedef struct Title Title;

#ifdef __cplusplus
extern "C" {
#endif
void Title_CheckInstall(Title *title);
void Title_Close(void);
void Title_CreateMobs(Title *title);
Title *Title_Ctor(Title *title);
void Title_DeleteEffects(Title *title);
void Title_Draw(Title *title);
void Title_DrawFade(Title *title);
void Title_DrawPressStart(Title *title);
void Title_Dtor(Title *title, int flags);
int Title_GetResult(void);
int Title_IsDone(void);
void Title_LoadAssets(void);
void Title_PlayCursorMotion(Title *title, int from, int to);
void Title_ReleasePack(void);
void Title_RequestPack(void);
void Title_StartFade(Title *title, int fadeFrom, int fadeTo, int fadeFrames);
void Title_Update(Title *title);
void Title_UpdateLoadSave(Title *title);
void Title_UpdateMenu(Title *title);
#ifdef __cplusplus
}
#endif

#endif
