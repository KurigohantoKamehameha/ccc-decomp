#ifndef GAME_SCROLL_BAR_STATE_FUNCS_H
#define GAME_SCROLL_BAR_STATE_FUNCS_H

typedef struct ScrollBarState ScrollBarState;

#ifdef __cplusplus
extern "C" {
#endif
void ScrollBarState_Assign(ScrollBarState *d, const ScrollBarState *s);
void ScrollBarState_Copy(ScrollBarState *d, const ScrollBarState *s);
void ScrollBarState_Dtor(void *p, int flag);
ScrollBarState *ScrollBarState_Init(ScrollBarState *state);
#ifdef __cplusplus
}
#endif

#endif
