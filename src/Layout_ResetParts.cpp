struct S1;
struct S1 { char pad0[0x20]; int f20; int f24; };
extern "C" int memset(int, int, int);
extern "C" void Layout_ResetParts(S1* p0){ if (p0->f20 == 0) { return; } memset(p0->f20, -1, (p0->f24 << 3)); return; }
