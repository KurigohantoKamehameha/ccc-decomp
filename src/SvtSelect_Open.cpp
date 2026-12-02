struct T { char b[0x210]; };
extern "C" struct T *D_08B65588;
extern "C" void *Mem_New(unsigned);
extern "C" void func_088A4CC4(struct T *);
extern "C" bool SvtSelect_Open(void){ if (!D_08B65588) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x210); if (p) { func_088A4CC4(p); r = p; } D_08B65588 = r; } return D_08B65588 != 0; }
