#include "game/fade_rect_funcs.h"

struct T {
    float a, b, c, d;
};

void FadeRect_SetRect(void *dArg, const Rect *rect)
{
    T *d = (T *)dArg;
    const T *s = (const T *)rect;
    *d = *s;
}
