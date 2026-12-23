#include "game/vec.h"

float func_08999448(float); float func_08999470(float);
void func_08919840(struct Vec3 *o, struct Vec3 *v, float a){ o->x = v->x * func_08999448(a) + v->z * func_08999470(a); o->y = v->y; o->z = v->z * func_08999448(a) - v->x * func_08999470(a); }
