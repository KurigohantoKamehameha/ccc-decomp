/* 0x088CD804 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x1BC]; int v; };
extern "C" int func_088CD804(S* s){ return s->v; }
