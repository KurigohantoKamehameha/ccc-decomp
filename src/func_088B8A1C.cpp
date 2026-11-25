/* 0x088B8A1C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { int v; };
extern "C" int func_088B8A1C(S* s){ return s->v; }
