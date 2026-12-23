struct S1;
struct S2;
struct S3;
struct S1 { char pad0[0x8]; S2* f8; char padC[0x4]; int f10; };
struct S2 { int f0[1]; };
struct S3 { int f0; };
extern "C" int MovieAudio_GetTime(S1* p0, S3* p1){ int ret; p1->f0 = p0->f8->f0[p0->f10]; ret = 0x0; return ret; }
