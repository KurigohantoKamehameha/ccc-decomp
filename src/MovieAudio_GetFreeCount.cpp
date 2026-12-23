struct S1;
struct S1 { char pad0[0x14]; int f14; int f18; };
extern "C" int MovieAudio_GetFreeCount(S1* p0){  return (p0->f18 - p0->f14); }
