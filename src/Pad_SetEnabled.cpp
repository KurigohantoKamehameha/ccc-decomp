struct Btn { int fC; unsigned int f10; };
struct Pad { unsigned char b0; char p[3]; int f4; int f8; Btn e[16]; };
extern "C" void Pad_Clear(Pad*);
extern "C" void Pad_SetEnabled(Pad* p, unsigned char a, unsigned char b){ if (p->b0 != a) { p->b0 = a; if (!b) { if (!a) Pad_Clear(p); else p->f8 = 0xFFFF; } } }
