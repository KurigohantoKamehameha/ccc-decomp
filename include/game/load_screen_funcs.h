#ifndef GAME_LOAD_SCREEN_FUNCS_H
#define GAME_LOAD_SCREEN_FUNCS_H

#include "game/addr.h"

typedef struct LoadScreen LoadScreen;

#ifdef __cplusplus
extern "C" {
#endif
void LoadScreen_AddTask(Addr screen);
void *LoadScreen_Ctor(LoadScreen *screen);
void LoadScreen_Draw(LoadScreen *screen);
void LoadScreen_Dtor(LoadScreen *screen, int flag);
void LoadScreen_LoadAssets(void);
void LoadScreen_SetMode(int mode);
void LoadScreen_Update(LoadScreen *screen);
#ifdef __cplusplus
}
#endif

#endif
