struct P2 { int a, b; };
struct T;
extern "C" T *g_SgDir; extern "C" P2 D_08B65580;
extern "C" void *Mem_New(unsigned);
extern "C" void func_088A37D4(T *, int);
extern "C" bool SgDir_Open(int a){ if (!g_SgDir) { D_08B65580.a = 0; D_08B65580.b = 0; T *r = 0; T *p = (T *)Mem_New(0x220); if (p) { func_088A37D4(p, a); r = p; } g_SgDir = r; } return g_SgDir != 0; }
