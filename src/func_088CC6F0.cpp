struct T;
extern "C" T *g_Choice;
extern "C" void *Mem_New(unsigned);
extern "C" void func_088CC8B8(T *);
extern "C" void func_088CC994(T *);
extern "C" void func_088CC6F0(void){ if (!g_Choice) { T *r = 0; T *p = (T *)Mem_New(0x290); if (p) { func_088CC8B8(p); r = p; } g_Choice = r; func_088CC994(r); } }
