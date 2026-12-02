/* 0x0889A82C — matches SNC 1.2.7503.0 -O2 CPP. */
struct T { char pad[0x44]; void *vt; char p[8]; char a[4]; };
extern "C" char D_08A2C988[1];
extern "C" void func_088B69F4(void *);
extern "C" void func_088F06EC(int);
extern "C" void func_088E5754(int);
extern "C" void func_088E46E4(int);
extern "C" void func_088B6764(void *, int);
extern "C" void func_0890F004(struct T *, int);
extern "C" void func_088E1B34(void *);
extern "C" void func_0889A82C(struct T *t, int f){ if (t) { t->vt = D_08A2C988; func_088B69F4(t->a); func_088F06EC(0x13C); func_088E5754(0x417); func_088E46E4(0x417); func_088B6764(t->a, 2); func_0890F004(t, 0); if (f & 1) func_088E1B34(t); } }
