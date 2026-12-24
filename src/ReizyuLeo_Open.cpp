struct T { char b[0xB0]; };
extern "C" struct T *g_ReizyuLeo;
extern "C" void *Mem_New(unsigned);
extern "C" void ReizyuLeo_LoadAssets(struct T *);
extern "C" bool ReizyuLeo_Open(void){ if (!g_ReizyuLeo) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0xB0); if (p) { ReizyuLeo_LoadAssets(p); r = p; } g_ReizyuLeo = r; } return g_ReizyuLeo != 0; }
