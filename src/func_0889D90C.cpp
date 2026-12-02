/* 0x0889D90C — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char p0[0x44]; void *f44; };
extern "C" char D_08A2CA18[1];
extern "C" void func_0888CD84(void *, int);
extern "C" void func_0889C9E0(void *, int);
extern "C" void func_0889F630(void *, int);
extern "C" void func_088A3DE8(void *, int);
extern "C" void func_088B6764(void *, int);
extern "C" void func_088BA88C(void *, int);
extern "C" void func_088D9D70(void *);
extern "C" void func_0890F004(void *, int);
extern "C" void func_089A2F6C(void *, int);
extern "C" void func_089A3244(void *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_0889D90C(struct T *t, int f){ if (t) { t->f44 = (void *)D_08A2CA18; func_088D9D70(D_08A2CA18); func_089A3244(((char *)t + 0x36D0), 2); func_089A3244(((char *)t + 0x36C0), 2); func_089A3244(((char *)t + 0x36B0), 2); func_089A3244(((char *)t + 0x36A0), 2); func_088A3DE8(((char *)t + 0x35A0), 2); func_0889C9E0(((char *)t + 0x310), 2); func_088BA88C(((char *)t + 0x2E0), 2); func_0889F630(((char *)t + 0x2C0), 2); func_0888CD84(((char *)t + 0x260), 2); func_089A2F6C(((char *)t + 0x230), 2); func_088B6764(((char *)t + 0x1D0), 2); func_088B6764(((char *)t + 0x170), 2); func_088B6764(((char *)t + 0x110), 2); func_088B6764(((char *)t + 0xB0), 2); func_088B6764(((char *)t + 0x50), 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
