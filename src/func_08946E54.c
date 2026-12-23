#include "game/vec.h"

float func_08946E0C(struct Vec3 *);
float func_08946E54(struct Vec3 *a, struct Vec3 *b){ struct Vec3 d; d.x = b->x - a->x; d.y = b->y - a->y; d.z = b->z - a->z; return func_08946E0C(&d); }
