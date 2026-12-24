#include "game/scroll_bar.h"
#include "game/scroll_bar_state_funcs.h"

ScrollBarState *ScrollBarState_Init(ScrollBarState *state)
{
    state->x = 0.0f;
    state->y = 0.0f;
    state->height = 0.0f;
    state->contentHeight = 0.0f;
    state->step = 0.0f;
    state->ratio = 1.0f;
    state->maxOffset = 0.0f;
    state->offset = 0.0f;
    state->barColor = -1;
    state->trackColor = 0xFF000000;
    state->drawMode = 0;
    state->layer = 0;
    state->priority = 0;
    state->visible = 1;
    state->enabled = 0;
    return state;
}
