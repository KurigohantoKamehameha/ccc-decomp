struct S1;
struct S1 { int f0; short f4; short f6; char pad8[0x40]; short f48; unsigned char f4A; unsigned char f4B; };
extern "C" int sceVfpuMemset(void*, int, int);
extern "C" int EffectTrack_Clear(S1* p0){ p0->f0 = 0; p0->f4 = 0; p0->f6 = 0; p0->f48 = -1; p0->f4A = 0; p0->f4B = 0; int r0 = sceVfpuMemset(((char*)p0 + 8), -1, 0x40); return r0; }
