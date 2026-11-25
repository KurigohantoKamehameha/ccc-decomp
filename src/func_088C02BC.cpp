/* 0x088C02BC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0xCC]; unsigned char v; };
extern "C" void func_088C02BC(S* s){ s->v = 1; }
