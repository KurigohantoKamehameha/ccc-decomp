struct T { char b[0xD0]; };
extern "C" struct T *g_Advice;
extern "C" void *Mem_New(unsigned);
extern "C" void Advice_Ctor(struct T *);
extern "C" bool Advice_Open(void){ if (!g_Advice) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0xD0); if (p) { Advice_Ctor(p); r = p; } g_Advice = r; } return g_Advice != 0; }
