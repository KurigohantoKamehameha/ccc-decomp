#ifndef GAME_SCREEN_FILTER_FUNCS_H
#define GAME_SCREEN_FILTER_FUNCS_H

typedef struct ScreenFilter ScreenFilter;

#ifdef __cplusplus
extern "C" {
#endif
void ScreenFilter_Clear(void);
void ScreenFilter_Draw(ScreenFilter *screenFilter);
void *ScreenFilter_Get(void);
void ScreenFilter_Set(int src);
void ScreenFilter_SetEnabled(int enabled);
#ifdef __cplusplus
}
#endif

#endif
