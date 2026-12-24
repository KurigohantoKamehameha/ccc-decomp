#ifndef GAME_LOAD_SCREEN_FUNCS_H
#define GAME_LOAD_SCREEN_FUNCS_H

struct LoadScreen;

extern "C" {
int LoadScreen_AddTask(int p0);
void *LoadScreen_Ctor(LoadScreen *screen);
void LoadScreen_Draw(LoadScreen *screen);
void LoadScreen_Dtor(LoadScreen *screen, int f);
void LoadScreen_LoadAssets(void);
void LoadScreen_SetMode(int param_1);
void LoadScreen_Update(LoadScreen *screen);
}

#endif
