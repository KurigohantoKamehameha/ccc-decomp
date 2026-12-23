struct F { char p[0x4C]; int f4C; int f50; char q[0x1F4 - 0x54]; int f1F4; char r[4]; int f1FC; };
struct F *Field_Get(void); void func_088F0A54(int); void ScreenFx_StartFieldFade(unsigned int, unsigned int, int);
void Field_ChangeArea(int a){ struct F *f = Field_Get(); if (!f) return; f->f50 = a; if (a == 0x20 || a == 0x21) func_088F0A54(0); else func_088F0A54(1); if (f->f1F4 > 0) { if (!f->f1FC) ScreenFx_StartFieldFade(0, 0xFF000000, f->f1F4); else ScreenFx_StartFieldFade(0xFFFFFF, 0xFFFFFFFF, f->f1F4); f->f4C = 13; } else f->f4C = 8; }
