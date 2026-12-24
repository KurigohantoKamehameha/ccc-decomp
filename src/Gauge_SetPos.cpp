#include "game/gauge_funcs.h"

struct T {
    float x, y;
    int a, b;
};

void Gauge_SetPos(Gauge *gauge, const Pos2W *pos2W)
{
    T *d = (T *)gauge;
    const T *s = (const T *)pos2W;
    *d = *s;
}
