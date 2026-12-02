/* 0x08875780 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C618[1];
extern "C" void func_0880559C(void *, int);
extern "C" void func_08873DCC(void *, int);
extern "C" void func_0888CD84(void *, int);
extern "C" void func_0889C9E0(void *, int);
extern "C" void func_088B6764(void *, int);
extern "C" void func_088BB8EC(void *, int);
extern "C" void func_0890F004(void *, int);
extern "C" void func_08988760(void *, int, int, void *, int, int);
extern "C" void func_089A0608(void *, int);
extern "C" void func_088B94F8(void);
extern "C" void func_088E1B34(void *);
extern "C" void func_08875780(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C618; func_08873DCC(((char *)t + 0x9C0), 2); func_0889C9E0(((char *)t + 0x930), 2); func_0880559C(((char *)t + 0x91C), 2); func_089A0608(((char *)t + 0x8EC), 2); func_088BB8EC(((char *)t + 0x8E0), 2); func_0888CD84(((char *)t + 0x880), 2); func_08988760(((char *)t + 0x7E0), 2, 0x50, func_088B94F8, 0, 0); func_08988760(((char *)t + 0x600), 6, 0x50, func_088B94F8, 0, 0); func_08988760(((char *)t + 0x420), 6, 0x50, func_088B94F8, 0, 0); func_08988760(((char *)t + 0x380), 2, 0x50, func_088B94F8, 0, 0); func_08988760(((char *)t + 0x2E0), 2, 0x50, func_088B94F8, 0, 0); func_08988760(((char *)t + 0x240), 2, 0x50, func_088B94F8, 0, 0); func_08988760(((char *)t + 0xB0), 5, 0x50, func_088B94F8, 0, 0); func_088B6764(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
