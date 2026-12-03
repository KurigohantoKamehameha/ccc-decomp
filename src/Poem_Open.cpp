struct T { char b[0xE0]; };
struct P2 { int a, b; };
extern "C" struct T *g_Poem;
extern "C" struct P2 D_08B65660;
extern "C" void *Mem_New(unsigned);
extern "C" void func_088D5388(struct T *);
extern "C" bool Poem_Open(void){ if (!g_Poem) { D_08B65660.a = 0; D_08B65660.b = 0; struct T *r = 0; struct T *p = (struct T *)Mem_New(0xE0); if (p) { func_088D5388(p); r = p; } g_Poem = r; } return g_Poem != 0; }
