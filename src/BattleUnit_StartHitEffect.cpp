struct S1 { char pad0[0x8]; int f8; int fC; int f10; char pad14[0x4]; int f18; char pad1C[0x15]; unsigned char f31; };
extern "C" int BattleUnit_CreateEffect(int, int, int, int, int, int);
extern "C" int BattleUnit_StartAction(int, int);
extern "C" void BattleUnit_StartHitEffect(int state, S1 *p1)
{
    BattleUnit_CreateEffect(state, p1->f10, p1->fC, p1->f8, p1->f31, 0);
    if (p1->f18 == -1) {
        return;
    }
    BattleUnit_StartAction(state, p1->f18);
}
