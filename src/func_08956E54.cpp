/* 0x08956E54 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x4]; signed char v; };
extern "C" signed char func_08956E54(S* s){ return s->v; }
