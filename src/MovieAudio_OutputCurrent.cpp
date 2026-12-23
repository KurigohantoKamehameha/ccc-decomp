struct S1;
struct S2;
struct S1 { char pad0[0x4]; S2* f4; char pad8[0x8]; int f10; };
struct S2 { int f0[1]; };
extern "C" int MovieAudio_Output(S1*, int, S2*);
extern "C" int MovieAudio_OutputCurrent(S1* p0){ MovieAudio_Output(p0, p0->f4->f0[p0->f10], p0->f4); return 0; }
