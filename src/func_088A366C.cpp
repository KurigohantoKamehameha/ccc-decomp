/* 0x088A366C — matches SNC 1.2.7503.0 -O2 CPP. */
struct P2 { int a, b; };
struct T;
extern "C" T *D_08A28F30; extern "C" P2 D_08B65580;
extern "C" void *func_088E1994(unsigned);
extern "C" void func_088A37D4(T *, int);
extern "C" bool func_088A366C(int a){ if (!D_08A28F30) { D_08B65580.a = 0; D_08B65580.b = 0; T *r = 0; T *p = (T *)func_088E1994(0x220); if (p) { func_088A37D4(p, a); r = p; } D_08A28F30 = r; } return D_08A28F30 != 0; }
