/* 0x0880F94C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x8]; int v; };
extern "C" int func_0880F94C(S* s){ return s->v; }
