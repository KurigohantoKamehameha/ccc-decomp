struct S1;
struct S1 { char pad0[0x88C]; int f88C; int f890; int f894; };
extern "C" int Battle_ResetCmds();
extern "C" S1* Battle_GetHud();
extern "C" int BattleHud_ShowTurnCount(S1*);
extern "C" void Battle_ResetTurn(void){ Battle_ResetCmds(); S1* r1 = Battle_GetHud(); if (r1 == 0) { return; } r1->f88C = 0x1; r1->f890 = 0; r1->f894 = 0; BattleHud_ShowTurnCount(r1); r1->f88C = -1; r1->f890 = 0; r1->f894 = -1; return; }
