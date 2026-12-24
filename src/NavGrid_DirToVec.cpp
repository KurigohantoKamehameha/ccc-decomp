#include "game/vec.h"

extern "C" {
void NavGrid_DirToVec(struct Vec3 *v, short d)
{
    v->x = 0.0f;
    v->y = 0.0f;
    v->z = 0.0f;
    if (d & 1)
        v->z = -1.0f;
    else if (d & 2)
        v->z = 1.0f;
    else if (d & 4)
        v->x = -1.0f;
    else if (d & 8)
        v->x = 1.0f;
}
}
