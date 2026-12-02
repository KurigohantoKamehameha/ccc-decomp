/* 0x088D7A9C — matches SNC 1.2.7503.0 -O2 CPP. */
extern "C" char D_11F4004[];
extern "C" char D_11F4005[];
struct T;
extern "C" struct T *D_08A29640;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088D9988(struct T *, int);
extern "C" void func_088180B8(void);
extern "C" void func_0895B1E8(void *);
extern "C" void func_0895B1E8(void *);
extern "C" void func_088D7A9C(int a){ func_088180B8(); func_0895B1E8(D_11F4004); func_0895B1E8(D_11F4005); if (!D_08A29640) { struct T *r = 0; struct T *p = (struct T *)func_088E1994(0x1D0); if (p) { func_088D9988(p, a); r = p; } D_08A29640 = r;  } }
