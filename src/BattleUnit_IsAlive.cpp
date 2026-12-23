struct S1;
struct S1 { int f0; };
extern "C" int Chara_GetHp(int);
extern "C" int BattleUnit_IsAlive(S1* p0){ int ret = 0x0; if (!(p0 == 0)) { int r0 = Chara_GetHp(p0->f0); ret = (0 < r0); } return ret; }
