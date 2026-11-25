/* 0x08887B54 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xAC4]; unsigned char v; };
extern "C" void func_08887B54(S* s){ s->v = 1; }
