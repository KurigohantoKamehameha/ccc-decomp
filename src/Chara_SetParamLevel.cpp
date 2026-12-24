struct S1;
struct S1 { char pad0[0xC]; int fC; char pad10[0x1B7C]; int f1B8C; int f1B90; };
extern "C" int Chara_InitParams(S1*, int, int, int);
extern "C" int Chara_RecalcMaxMp(S1*, int);
extern "C" int Chara_FillMp(S1*, int, int);
extern "C" void Chara_SetParamLevel(S1* p0, int p1){ if (p0->fC == 0) { return; } if (p0->fC == 0x1) { return; } p0->f1B90 = p1; Chara_InitParams(p0, 0x1, p0->f1B8C, 0x1); Chara_RecalcMaxMp(p0, 0); Chara_FillMp(p0, 0x1, 0); return; }
