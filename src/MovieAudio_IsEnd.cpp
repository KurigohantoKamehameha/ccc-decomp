struct S1;
struct S1 { char pad0[0x20]; int f20; };
extern "C" int MovieSync_GetFlags(int, void*);
extern "C" int MovieAudio_IsEnd(S1* p0){ int l0; MovieSync_GetFlags(p0->f20, (&l0)); if ((l0 & 0x20) == 0) { return 0; } return 0x1; }
