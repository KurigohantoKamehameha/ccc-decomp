struct S1;
struct S1 { char pad0[0x8]; int f8; char padC[0x8]; int f14; };
extern "C" int TexBank_Get(int, int);
extern "C" int SgAsset_IsLoaded(S1* p0){ if (!(p0->f14 >= 0)) { return ((unsigned int)p0->f8 < 1); } int r0 = TexBank_Get(p0->f14, p0->f14); return (r0 != 0); }
