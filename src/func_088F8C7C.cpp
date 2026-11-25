/* 0x088F8C7C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * AddRef for another class (same code as func_088F83A0). */
struct O { int a, b, c; int fC; };
extern "C" O* func_088F8C7C(O* o){ if (o) o->fC++; return o; }
