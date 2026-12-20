struct P2 { int a, b; };
struct T;
extern "C" T *g_Mission; extern "C" P2 D_08B654E0;
extern "C" void *Mem_New(unsigned);
extern "C" void Mission_Ctor(T *, int);
extern "C" bool Mission_Open(int a){ if (!g_Mission) { D_08B654E0.a = 0; D_08B654E0.b = 0; T *r = 0; T *p = (T *)Mem_New(0xE0); if (p) { Mission_Ctor(p, a); r = p; } g_Mission = r; } return g_Mission != 0; }
