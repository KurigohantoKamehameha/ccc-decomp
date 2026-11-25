/* 0x08898CCC — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x324]; void* v; };
extern "C" void func_088A438C(void*);
extern "C" void func_08898CCC(S* s){ func_088A438C(s->v); }
