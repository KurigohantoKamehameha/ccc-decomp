struct T { char b[0xB0]; };
extern "C" struct T *D_08A28D68;
extern "C" void *Mem_New(unsigned);
extern "C" void ReizyuLeo_LoadAssets(struct T *);
extern "C" bool ReizyuLeo_Open(void){ if (!D_08A28D68) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0xB0); if (p) { ReizyuLeo_LoadAssets(p); r = p; } D_08A28D68 = r; } return D_08A28D68 != 0; }
