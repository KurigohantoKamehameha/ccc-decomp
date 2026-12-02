struct S { char pad[0x8]; void* v; };
extern "C" void sceMpegRingbufferAvailableSize(void*);
extern "C" void Movie_RingFree(S* s){ sceMpegRingbufferAvailableSize(s->v); }
