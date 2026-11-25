/* 0x089180B0 — matches SNC 1.2.7503.0 -O2 -Xc=cp.
 * One-line accessor or forwarder, drafted from its instruction pattern (tools/autogen.py). */
struct S { char pad[0x8]; void* v; };
extern "C" void sceMpegRingbufferAvailableSize(void*);
extern "C" void func_089180B0(S* s){ sceMpegRingbufferAvailableSize(s->v); }
