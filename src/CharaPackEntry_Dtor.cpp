struct S1;
struct S1 { char pad0[0xAB]; unsigned char fAB; unsigned char fAC; unsigned char fAD; };
extern "C" int Mem_Free(S1*, int);
extern "C" void CharaPackEntry_Dtor(S1* p0, int p1){ if (p0 == 0) { return; } p0->fAB = 0; p0->fAC = 0; p0->fAD = 0; if ((p1 & 0x1) == 0) { return; } Mem_Free(p0, (p1 & 0x1)); return; }
