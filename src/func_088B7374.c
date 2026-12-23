#include "game/vec.h"

struct Vec3W *func_088B8A24(int, int);
int func_088B7374(int a, int b, struct Vec3W *out){ struct Vec3W *p = func_088B8A24(a, b); if (p) { *out = *p; return 1; } return 0; }
