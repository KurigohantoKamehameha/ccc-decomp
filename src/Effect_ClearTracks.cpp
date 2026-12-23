struct S1;
struct S1 { char pad0[0xD2]; unsigned char fD2; char padD3[0x5]; int fD8; };
extern "C" int sceVfpuMemset(void*, int, int);
extern "C" int Effect_ClearTracks(S1* p0){ int r0 = sceVfpuMemset(((char*)p0 + 146), -1, 0x40); p0->fD2 = 0; p0->fD8 = 0; return r0; }
