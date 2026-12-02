/* 0x08887000 — matches SNC 1.2.7503.0 -O2 CPP. */
struct T; struct P2 { int a, b; };
extern "C" T *D_08A28B28; extern "C" P2 D_08B64FF8;
extern "C" void *func_088E1994(unsigned); extern "C" void func_08887670(T *);
extern "C" bool func_08887000(void){ if (!D_08A28B28) { T *r = 0; T *p = (T *)func_088E1994(0xAD0); if (p) { func_08887670(p); r = p; } D_08A28B28 = r; D_08B64FF8.a = 0; D_08B64FF8.b = 0; } return D_08A28B28 != 0; }
