struct S { char pad[0x48]; int f; char p[0x528 - 0x4C]; int a, b; float x, y; int c; float z; };
extern "C" void GameCamera_StartOrbit(struct S *s, int a, int b, float x, float y, int c, float z){ s->a = a; s->b = b; s->x = x; s->y = y; s->c = c; s->z = z; s->f |= 0x20; }
