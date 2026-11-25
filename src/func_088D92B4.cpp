/* 0x088D92B4 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xDC]; unsigned char v; };
extern "C" void func_088D92B4(S* s){ s->v = 1; }
