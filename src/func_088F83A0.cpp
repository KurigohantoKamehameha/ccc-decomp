/* 0x088F83A0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * AddRef: increments the reference count at +0xC and returns the object. */
struct O { int a, b, c; int fC; };
extern "C" O* func_088F83A0(O* o){ if (o) o->fC++; return o; }
