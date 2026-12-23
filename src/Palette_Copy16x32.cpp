struct S1;
struct S1 { char pad0[0xC]; int fC; };
extern "C" int Palette_GetKind(S1*);
extern "C" int memcpy(int, int, int);
extern "C" unsigned char Palette_Copy16x32(S1* p0, int p1){ if (p1 == 0) { return 0; } int r0 = Palette_GetKind(p0); if (r0 != 0x1) { return 0; } memcpy(p1, p0->fC, 0x40); return 0x1; }
