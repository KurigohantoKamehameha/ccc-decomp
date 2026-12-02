struct S { char pad[0x8]; void* v; };
extern "C" void sceMpegRingbufferAvailableSize(void*);
extern "C" void func_089180B0(S* s){ sceMpegRingbufferAvailableSize(s->v); }
