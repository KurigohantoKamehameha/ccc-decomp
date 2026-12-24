struct S1;
struct S2;
struct S1 { float value; };
struct S2 { float value; };
extern "C" float BattleUnit_GetHpPercent(S1* p0, S2* p1){ if (!!(p0->value < p1->value)) { return ((p0->value / p1->value) * 100.0f); } return 100.0f; }
