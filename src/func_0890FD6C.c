#include "game/vec.h"

float func_0890FAAC(void); float func_08988E4C(float); float func_08988F74(float);
void func_0890FD6C(struct Vec3 *out, struct Vec3 *in){ struct Vec3 r; float a = func_0890FAAC(); r.x = in->x * func_08988E4C(a) + in->z * func_08988F74(a); r.y = in->y; r.z = in->z * func_08988E4C(a) - in->x * func_08988F74(a); *out = r; }
