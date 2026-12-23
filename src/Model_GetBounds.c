#include "game/vec.h"
#include "game/model.h"
typedef struct Box { char pad[0x20]; Vec3 lo; Vec3 hi; } Box;

void Model_GetBounds(Model *o, Vec4 *hi, Vec4 *lo)
{
    Vec4 b, a;
    a.x = ((Box *)o->data)->lo.x * o->scale;
    a.y = ((Box *)o->data)->lo.y * o->scale;
    a.z = ((Box *)o->data)->lo.z * o->scale;
    b.x = ((Box *)o->data)->hi.x * o->scale;
    b.y = ((Box *)o->data)->hi.y * o->scale;
    b.z = ((Box *)o->data)->hi.z * o->scale;
    if (hi) { hi->x = b.x; hi->y = b.y; hi->z = b.z; }
    if (lo) { lo->x = a.x; lo->y = a.y; lo->z = a.z; }
}
