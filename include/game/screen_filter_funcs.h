#ifndef GAME_SCREEN_FILTER_FUNCS_H
#define GAME_SCREEN_FILTER_FUNCS_H

extern "C" {
int ScreenFilter_Clear(void);
void *ScreenFilter_Get(void);
void ScreenFilter_Set(int p0);
void ScreenFilter_SetEnabled(int x);
}

#endif
