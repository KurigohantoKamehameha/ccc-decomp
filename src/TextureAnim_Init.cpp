struct S2;
struct S1;
struct S2 { char pad0[0x4]; signed char f4; char pad5[0x3]; short f8; short fA; };
struct S1 { char pad0[0x3]; signed char f3; char pad4[0x4]; short f8; short fA; };
extern "C" int KeyAnim_Clear(S2*);
extern "C" S1* KeyAnim_GetKey(int, int, int);
extern "C" int KeyAnim_CheckKeys(S2*, int, int);
extern "C" void TextureAnim_Init(S2* p0, int p1){ KeyAnim_Clear(p0); if (!(p1 == 0)) { S1* r1 = KeyAnim_GetKey(p1, 0xC, 0); p0->f8 = r1->f8; p0->fA = r1->fA; p0->f4 = ((p0->f4 & -5) | (((r1->f3 & 0xFF) & 0x1) << 2)); KeyAnim_CheckKeys(p0, p1, 0xC); } return; }
