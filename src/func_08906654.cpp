#include "game/vec.h"

extern "C" float sqrtf(float);
extern "C" float func_08906654(const Vec4* p, const Vec4* n){ return (n->x * p->x + n->y * p->y + n->z * p->z + n->w) / sqrtf(n->x * n->x + n->y * n->y + n->z * n->z); }
