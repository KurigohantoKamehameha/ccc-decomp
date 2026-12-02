struct T { char b[0x50]; };
extern "C" struct T *D_08A2B650;
extern "C" void *Mem_New(unsigned);
extern "C" void func_0896C0A0(struct T *);
extern "C" bool func_0896BE8C(void){ if (!D_08A2B650) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x50); if (p) { func_0896C0A0(p); r = p; } D_08A2B650 = r; } return D_08A2B650 != 0; }
