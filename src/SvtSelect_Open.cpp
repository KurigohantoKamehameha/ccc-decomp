struct T { char b[0x210]; };
extern "C" struct T *g_SvtSelect;
extern "C" void *Mem_New(unsigned);
extern "C" void SvtSelect_Ctor(struct T *);
extern "C" bool SvtSelect_Open(void){ if (!g_SvtSelect) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x210); if (p) { SvtSelect_Ctor(p); r = p; } g_SvtSelect = r; } return g_SvtSelect != 0; }
