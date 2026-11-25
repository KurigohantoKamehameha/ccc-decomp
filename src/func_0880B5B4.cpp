/* 0x0880B5B4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xA00]; int v; };
extern "C" int func_0880B5B4(S* s){ return s->v; }
