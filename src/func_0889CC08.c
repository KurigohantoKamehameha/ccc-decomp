struct O { float f0, f4; int f8, fC; float f10; int f14, f18; float f1C; int f20; float f24; int f28; int f2C; char p[0x3C - 0x30]; unsigned char f3C; };
void func_0889D1A4(struct O *, float, float, float, float, int);
void func_0889CC08(struct O *o){ if (!o->f3C) return; func_0889D1A4(o, o->f0, o->f4, 4.0f, o->f10, o->f2C); func_0889D1A4(o, o->f0 + 1.0f, o->f4 + 1.0f + o->f24, 2.0f, (float)(int)((o->f10 - 2.0f) * o->f1C), o->f28); }
