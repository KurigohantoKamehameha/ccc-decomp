#ifndef GAME_SCROLL_BAR_FUNCS_H
#define GAME_SCROLL_BAR_FUNCS_H

typedef struct BarData BarData;
typedef struct ScrollBar ScrollBar;

#ifdef __cplusplus
extern "C" {
#endif
void *ScrollBar_Ctor(ScrollBar *bar);
void ScrollBar_Draw(ScrollBar *bar);
void ScrollBar_DrawRect(ScrollBar *bar, int color, float x, float y, float dx, float dy);
void ScrollBar_Dtor(void *p, int flag);
int ScrollBar_GetLayer(ScrollBar *bar);
int ScrollBar_GetPriority(ScrollBar *bar);
void ScrollBar_Release(void *arg0);
void ScrollBar_SaveState(ScrollBar *state);
void ScrollBar_ScrollDown(ScrollBar *bar, int arg1);
void ScrollBar_ScrollUp(ScrollBar *bar, int arg1);
void ScrollBar_SetAdditive(ScrollBar *bar);
void ScrollBar_SetAlpha(ScrollBar *bar, unsigned char a);
void ScrollBar_SetAlphaFromColor(ScrollBar *bar, int col);
void ScrollBar_SetBarColor(ScrollBar *bar, int barColor);
void ScrollBar_SetLayer(ScrollBar *bar, int layer);
void ScrollBar_SetPos(void *dArg, const void *sArg);
void ScrollBar_SetPriority(ScrollBar *bar, int priority);
void ScrollBar_Setup(void *bar, int b, int c, float x, float y, float z);
void ScrollBar_SetupEx(ScrollBar *bar, float height, float contentHeight, int barColor, int trackColor, float t, int e, int f);
void ScrollBar_SwapState(ScrollBar *state);
void ScrollBar_ToEnd(ScrollBar *bar);
void ScrollBar_ToTop(ScrollBar *bar);
void ScrollBar_Update(BarData *arg0);
#ifdef __cplusplus
}
#endif

#endif
