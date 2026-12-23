#include "game/vec.h"

struct S { char pad[0x630]; int m; };
extern "C" void func_08810CE8(void *, struct Vec4 *);
extern "C" void func_0881FB24(struct S *s, float x, float y, float z){ struct Vec4 v; v.x = x; v.y = y; v.z = z; func_08810CE8(&s->m, &v); }
