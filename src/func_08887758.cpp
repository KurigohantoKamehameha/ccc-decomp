/* 0x08887758 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2C768[1];
extern "C" void func_0880559C(void *, int);
extern "C" void func_0888CD84(void *, int);
extern "C" void func_0889C9E0(void *, int);
extern "C" void func_088B6764(void *, int);
extern "C" void func_088BB8EC(void *, int);
extern "C" void func_0890F004(void *, int);
extern "C" void func_08988760(void *, int, int, void *, int, int);
extern "C" void func_089A1458(void *, int);
extern "C" void func_089A1330(void);
extern "C" void func_089A13A4(void);
extern "C" void func_088E1B34(void *);
extern "C" void func_08887758(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2C768; func_089A1458(((char *)t + 0xA8C), 2); func_0880559C(((char *)t + 0xA80), 2); func_0889C9E0(((char *)t + 0x9F0), 2); func_088BB8EC(((char *)t + 0x9DC), 2); func_088BB8EC(((char *)t + 0x9D0), 2); func_0888CD84(((char *)t + 0x970), 2); func_08988760(((char *)t + 0x830), 2, 0xA0, func_089A13A4, 0, 0); func_08988760(((char *)t + 0xB0), 6, 0x140, func_089A1330, 0, 0); func_088B6764(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
