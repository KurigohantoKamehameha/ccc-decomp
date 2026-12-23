struct S1;
struct S1 { int f0; };
extern "C" int Chara_GetScaledMaxHp(int, int);
extern "C" int Chara_SetMaxHp(int, int);
extern "C" int Chara_FillHp(int, int, int);
extern "C" int BattleUnit_InitHp(S1* p0){ int r0 = Chara_GetScaledMaxHp(p0->f0, 0); Chara_SetMaxHp(p0->f0, r0); int r2 = Chara_FillHp(p0->f0, 0, 0); return r2; }
