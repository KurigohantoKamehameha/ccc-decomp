#include "game/vec.h"

float func_08999448(float); float func_08999470(float);
void Vec3_RotateX(struct Vec3 *o, struct Vec3 *v, float a){ o->x = v->x; o->y = v->y * func_08999448(a) - v->z * func_08999470(a); o->z = v->y * func_08999470(a) + v->z * func_08999448(a); }
