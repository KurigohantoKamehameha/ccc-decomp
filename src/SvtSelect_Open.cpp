struct T { char b[0x210]; };
extern "C" struct T *g_SvtSelect;
extern "C" void *Mem_New(unsigned);
extern "C" void func_088A4CC4(struct T *);
extern "C" bool SvtSelect_Open(void){ if (!g_SvtSelect) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x210); if (p) { func_088A4CC4(p); r = p; } g_SvtSelect = r; } return g_SvtSelect != 0; }
