/* 0x088D6788 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x2CF4]; int v; };
extern "C" int func_088D6788(S* s){ return s->v; }
