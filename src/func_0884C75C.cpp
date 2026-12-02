struct T;
extern "C" T *g_Battle;
extern "C" void *Mem_New(unsigned);
extern "C" void func_08853334(T *, int);
extern "C" void func_0883FAEC(void);
extern "C" bool func_0884C75C(int a){ if (!g_Battle) { func_0883FAEC(); T *r = 0; T *p = (T *)Mem_New(0x45C); if (p) { func_08853334(p, a); r = p; } g_Battle = r; } return g_Battle != 0; }
