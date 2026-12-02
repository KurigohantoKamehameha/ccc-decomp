struct Btn { int fC; unsigned int f10; };
struct Pad { unsigned char b0; char p[3]; int f4; int f8; Btn e[16]; };
extern "C" void func_0890E89C(Pad* p){ int i; for (i = 0; i < 16; i++) { p->e[i].fC = 3; p->e[i].f10 = 0; } p->f8 = 0xFFFF; }
