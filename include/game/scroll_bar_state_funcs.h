#ifndef GAME_SCROLL_BAR_STATE_FUNCS_H
#define GAME_SCROLL_BAR_STATE_FUNCS_H

struct BarData;
struct ScrollBarState;

extern "C" {
void ScrollBarState_Assign(BarData *d, const BarData *s);
void ScrollBarState_Copy(BarData *d, const BarData *s);
void ScrollBarState_Dtor(void *p, int flag);
ScrollBarState *ScrollBarState_Init(ScrollBarState *state);
}

#endif
