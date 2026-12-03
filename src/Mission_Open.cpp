struct P2 { int a, b; };
struct T;
extern "C" T *g_Mission; extern "C" P2 D_08B654E0;
extern "C" void *Mem_New(unsigned);
extern "C" void func_0888D75C(T *, int);
extern "C" bool Mission_Open(int a){ if (!g_Mission) { D_08B654E0.a = 0; D_08B654E0.b = 0; T *r = 0; T *p = (T *)Mem_New(0xE0); if (p) { func_0888D75C(p, a); r = p; } g_Mission = r; } return g_Mission != 0; }
