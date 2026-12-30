#ifndef GAME_SCROLL_BAR_FUNCS_H
#define GAME_SCROLL_BAR_FUNCS_H

typedef struct ScrollBar ScrollBar;

#ifdef __cplusplus
extern "C" {
#endif
ScrollBar *ScrollBar_Ctor(ScrollBar *bar);
void ScrollBar_Draw(ScrollBar *bar);
void ScrollBar_DrawRect(ScrollBar *bar, float x, float y, float width, float height, int color);
void ScrollBar_Dtor(ScrollBar *bar, int flag);
int ScrollBar_GetLayer(ScrollBar *bar);
int ScrollBar_GetPriority(ScrollBar *bar);
void ScrollBar_Release(ScrollBar *bar);
void ScrollBar_SaveState(ScrollBar *state);
void ScrollBar_ScrollDown(ScrollBar *bar, int steps);
void ScrollBar_ScrollUp(ScrollBar *bar, int steps);
void ScrollBar_SetAdditive(ScrollBar *bar);
void ScrollBar_SetAlpha(ScrollBar *bar, unsigned char a);
void ScrollBar_SetAlphaFromColor(ScrollBar *bar, int col);
void ScrollBar_SetBarColor(ScrollBar *bar, int barColor);
void ScrollBar_SetLayer(ScrollBar *bar, int layer);
void ScrollBar_SetPos(ScrollBar *bar, const void *pos);
void ScrollBar_SetPriority(ScrollBar *bar, int priority);
void ScrollBar_Setup(ScrollBar *bar, float x, float y, float z, int b, int c);
void ScrollBar_SetupEx(ScrollBar *bar, float height, float contentHeight, int barColor, float itemCount, int trackColor, int layer, int priority);
void ScrollBar_SwapState(ScrollBar *state);
void ScrollBar_ToEnd(ScrollBar *bar);
void ScrollBar_ToTop(ScrollBar *bar);
void ScrollBar_Update(ScrollBar *bar);
#ifdef __cplusplus
}
#endif

#endif
