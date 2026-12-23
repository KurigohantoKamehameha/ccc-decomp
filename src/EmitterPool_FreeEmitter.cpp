struct S1;
struct S1 { char pad0[0xD8]; short fD8; };
extern "C" int EmitterPool_FreeIndex(int);
extern "C" int EmitterPool_FreeEmitter(S1* p0){ int r0 = EmitterPool_FreeIndex(p0->fD8); return r0; }
