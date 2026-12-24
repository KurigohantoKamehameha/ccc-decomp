#include "game/vec3_funcs.h"

struct T {
    float a, b, c;
    int d;
};

void *Vec3_CopyIfSet(void *d, const void *s)
{
    if ((const T *)s)
        *((T *)d) = *((const T *)s);
    return ((T *)d);
}
