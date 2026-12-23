struct S1;
struct S2;
struct S1 { float f0; };
struct S2 { float f0; };
extern "C" float BattleUnit_GetHpPercent(S1* p0, S2* p1){ if (!!(p0->f0 < p1->f0)) { return ((p0->f0 / p1->f0) * 100.0f); } return 100.0f; }
