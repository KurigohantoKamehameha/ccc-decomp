#include "game/scroll_bar_state_funcs.h"

struct V {
    int a, b, c, d;
    float e, f, g, h, i, j;
    int k, l, m, n, o, p;
};

void ScrollBarState_Assign(BarData *d, const BarData *s)
{
    *((V *)d) = *((const V *)s);
}
