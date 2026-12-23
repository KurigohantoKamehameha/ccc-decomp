#include "game/vec.h"

struct S { char pad[0x630]; int m; };
extern "C" void LookAt_SetPointTarget(void *, struct Vec4 *);
extern "C" void Actor_LookAtPoint(struct S *s, float x, float y, float z){ struct Vec4 v; v.x = x; v.y = y; v.z = z; LookAt_SetPointTarget(&s->m, &v); }
