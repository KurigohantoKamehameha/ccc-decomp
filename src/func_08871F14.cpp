struct T;
extern "C" T *g_Bpt;
extern "C" void *Mem_New(unsigned);
extern "C" void func_0887207C(T *);
extern "C" void func_08872110(T *);
extern "C" void func_08871F14(void){ if (!g_Bpt) { T *r = 0; T *p = (T *)Mem_New(0x60); if (p) { func_0887207C(p); r = p; } g_Bpt = r; func_08872110(r); } }
