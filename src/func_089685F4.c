struct F { char p[0x4C]; int f4C; int f50; char q[0x1F4 - 0x54]; int f1F4; char r[4]; int f1FC; };
struct F *Field_Get(void); void func_088F0A54(int); void func_0895C270(unsigned int, unsigned int, int);
void func_089685F4(int a){ struct F *f = Field_Get(); if (!f) return; f->f50 = a; if (a == 0x20 || a == 0x21) func_088F0A54(0); else func_088F0A54(1); if (f->f1F4 > 0) { if (!f->f1FC) func_0895C270(0, 0xFF000000, f->f1F4); else func_0895C270(0xFFFFFF, 0xFFFFFFFF, f->f1F4); f->f4C = 13; } else f->f4C = 8; }
