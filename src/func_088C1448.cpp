/* 0x088C1448 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CCB0[1];
extern "C" void func_0880559C(void *, int);
extern "C" void func_08805648(void *);
extern "C" void func_08873DCC(void *, int);
extern "C" void func_088C5C08(void *);
extern "C" void func_0890F004(void *, int);
extern "C" void func_08988760(void *, int, int, void *, int, int);
extern "C" void func_088B94F8(void);
extern "C" void func_088E1B34(void *);
extern "C" void func_088C1448(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CCB0; func_08805648(((char *)t + 0x164)); func_088C5C08(((char *)t + 0x150)); func_08873DCC(((char *)t + 0x14C0), 2); func_0880559C(((char *)t + 0x164), 2); func_08988760(((char *)t + 0x60), 3, 0x50, func_088B94F8, 0, 0); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
