#include "game/scroll_bar.h"
#include "game/scroll_bar_funcs.h"

extern "C" {
struct Snapshot {
    int word00;
    int word04;
    int word08;
    int word0C;
    float value10;
    float value14;
    float value18;
    float value1C;
    float value20;
    float value24;
    int word28;
    int word2C;
    int word30;
    int word34;
    int word38;
    int word3C;
};

void ScrollBar_SwapState(ScrollBar *state)
{
    Snapshot previous = (*(Snapshot *)&state->current);
    (*(Snapshot *)&state->current) = (*(Snapshot *)&state->saved);
    (*(Snapshot *)&state->saved) = previous;
}
}
