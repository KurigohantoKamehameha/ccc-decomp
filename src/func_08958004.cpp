/* 0x08958004 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T;
extern "C" T *D_08A2B538;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_08958204(T *);
extern "C" void func_08958310(T *);
extern "C" bool func_08958004(void){ if (!D_08A2B538) { T *r = 0; T *p = (T *)func_088E1994(0x100); if (p) { func_08958204(p); r = p; } D_08A2B538 = r; func_08958310(r); } return D_08A2B538 != 0; }
