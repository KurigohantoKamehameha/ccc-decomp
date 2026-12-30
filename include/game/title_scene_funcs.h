#ifndef GAME_TITLE_SCENE_FUNCS_H
#define GAME_TITLE_SCENE_FUNCS_H

#include "game/bool.h"

typedef struct TitleScene TitleScene;

#ifdef __cplusplus
extern "C" {
#endif
void TitleScene_Close(int unused, int unused2, int unused3, int unused4);
void *TitleScene_Ctor(TitleScene *scene);
void TitleScene_Destroy(void);
void TitleScene_DestroyTrap(void);
void TitleScene_Draw(void);
void TitleScene_Dtor(TitleScene *titleScene, int flags);
int TitleScene_IsPackReady(TitleScene *titleScene);
int TitleScene_IsReleased(void *unused);
void TitleScene_Open(void);
void TitleScene_Update(TitleScene *titleScene);
int TitleScene_UpdateClose(void);
int TitleScene_UpdateOpen(int unused, int unused2, int unused3, int unused4);
#ifdef __cplusplus
bool TitleScene_Create(void);
}
#endif

#endif
