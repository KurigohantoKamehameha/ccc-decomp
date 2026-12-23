struct S { char pad[0x39C]; float a, b, c, d; };
extern "C" void Battle_SetCameraAngles(struct S *s, float a, float b, float c, float d){ s->a = a; s->b = b; s->c = c; s->d = d; }
