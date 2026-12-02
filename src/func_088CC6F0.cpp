/* 0x088CC6F0 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" T *D_08A29550;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088CC8B8(T *);
extern "C" void func_088CC994(T *);
extern "C" void func_088CC6F0(void){ if (!D_08A29550) { T *r = 0; T *p = (T *)func_088E1994(0x290); if (p) { func_088CC8B8(p); r = p; } D_08A29550 = r; func_088CC994(r); } }
