struct S { char pad[0x388]; int a, b; float x, y, z; };
extern "C" void Battle_SetCameraPoint(struct S *s, int a, int b, float x, float y, float z){ s->a = a; s->b = b; s->x = x; s->y = y; s->z = z; }
