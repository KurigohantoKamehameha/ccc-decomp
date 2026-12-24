#include "game/layout_funcs.h"
#include "game/mob_funcs.h"

inline void Swap(float *a, float *b)
{
    float t = *a;
    *a = *b;
    *b = t;
}

void Layout_ApplySwapMatrix(Layout *layout, LayoutBind *bind)
{
    int i = bind->first;
    int j = bind->second;
    if (i >= 0 && j >= 0) {
        float *a = 0;
        float *b = 0;
        Mob_GetPartMatrix(layout->mob->layout, i, &a);
        Mob_GetPartMatrix(layout->mob->layout, j, &b);
        Swap(&a[0], &b[0]);
        Swap(&a[1], &b[1]);
        Swap(&a[2], &b[2]);
        Swap(&a[3], &b[3]);
        Swap(&a[4], &b[4]);
        Swap(&a[5], &b[5]);
        Swap(&a[6], &b[6]);
        Swap(&a[7], &b[7]);
        Swap(&a[8], &b[8]);
        Swap(&a[9], &b[9]);
        Swap(&a[10], &b[10]);
        Swap(&a[11], &b[11]);
        Mob_SetPartMatrix(layout->mob->layout, i, a);
        Mob_SetPartMatrix(layout->mob->layout, j, b);
    }
}
