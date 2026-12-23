struct T { char b[0xD0]; };
struct P2 { int a, b; };
extern "C" struct T *g_DayEnd;
extern "C" struct P2 D_08B655C8;
extern "C" void *Mem_New(unsigned);
extern "C" void DayEnd_Ctor(struct T *);
extern "C" bool DayEnd_Open(void){ if (!g_DayEnd) { D_08B655C8.a = 0; D_08B655C8.b = 0; struct T *r = 0; struct T *p = (struct T *)Mem_New(0xD0); if (p) { DayEnd_Ctor(p); r = p; } g_DayEnd = r; } return g_DayEnd != 0; }
