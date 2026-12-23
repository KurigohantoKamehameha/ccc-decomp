#include "game/vec.h"

float Angle_ToRad(void); float func_08988E4C(float); float func_08988F74(float);
void Angle_RotateY(struct Vec3 *out, struct Vec3 *in){ struct Vec3 r; float a = Angle_ToRad(); r.x = in->x * func_08988E4C(a) + in->z * func_08988F74(a); r.y = in->y; r.z = in->z * func_08988E4C(a) - in->x * func_08988F74(a); *out = r; }
