#ifndef GAME_TUTORIAL_FUNCS_H
#define GAME_TUTORIAL_FUNCS_H

typedef struct Tutorial Tutorial;

#ifdef __cplusplus
extern "C" {
#endif
void *Tutorial_Ctor(Tutorial *tutorial, int page);
void Tutorial_Draw(Tutorial *tutorial);
void Tutorial_Dtor(Tutorial *tutorial, int flags);
int Tutorial_IsLoaded(void);
int Tutorial_IsOpen(void);
int Tutorial_IsReady(Tutorial *tutorial);
int Tutorial_LoadAssets(Tutorial *self);
void Tutorial_LoadPack(Tutorial *tutorial, int id);
void Tutorial_Open(int kind);
void Tutorial_RequestPack(int page);
void Tutorial_SetPage(Tutorial *tutorial, int page);
void Tutorial_Unload(Tutorial *tutorial);
void Tutorial_Update(Tutorial *tutorial);
#ifdef __cplusplus
}
#endif

#endif
