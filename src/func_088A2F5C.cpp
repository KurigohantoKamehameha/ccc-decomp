/* 0x088A2F5C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x100]; int v; };
extern "C" int func_088A2F5C(S* s){ return s->v; }
