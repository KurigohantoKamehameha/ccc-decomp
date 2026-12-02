struct T { char b[0x200]; };
extern "C" struct T *D_08A2B580;
extern "C" void *Mem_New(unsigned);
extern "C" void func_08960418(struct T *);
extern "C" bool func_0895DF14(void){ if (!D_08A2B580) { struct T *r = 0; struct T *p = (struct T *)Mem_New(0x200); if (p) { func_08960418(p); r = p; } D_08A2B580 = r; } return D_08A2B580 != 0; }
