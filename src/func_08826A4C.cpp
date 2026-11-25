/* 0x08826A4C — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x1B90]; void* v; };
extern "C" void func_08823DAC(void*);
extern "C" void func_08826A4C(S* s){ func_08823DAC(s->v); }
