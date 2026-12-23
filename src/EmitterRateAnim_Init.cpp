struct S2;
struct S1;
struct S2 { char pad0[0x8]; float f8; short fC; };
struct S1 { char pad0[0x8]; unsigned short f8; char padA[0x2]; float fC; };
extern "C" int KeyAnim_Clear(S2*);
extern "C" S1* KeyAnim_GetKey(int, int, int);
extern "C" int KeyAnim_CheckKeys(S2*, int, int, float);
extern "C" void EmitterRateAnim_Init(S2* p0, int p1){ KeyAnim_Clear(p0); if (p1 == 0) { return; } S1* r1 = KeyAnim_GetKey(p1, 0x10, 0); p0->fC = r1->f8; p0->f8 = r1->fC; KeyAnim_CheckKeys(p0, p1, 0x10, r1->fC); return; }
