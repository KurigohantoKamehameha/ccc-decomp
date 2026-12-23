struct S1;
struct S1 { char pad0[0xCC]; int fCC; char padD0[0x4]; unsigned char fD4; };
extern "C" int EventUI_PlayMotion(S1*, int, int);
extern "C" int EventUI_SetMotion(S1* p0, int p1, int p2){ p0->fCC = p1; p0->fD4 = (p2 & 0xFF); int r0 = EventUI_PlayMotion(p0, p1, (p2 & 0xFF)); return r0; }
