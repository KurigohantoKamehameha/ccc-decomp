extern "C" int BattleUnit_CheckCond(int, int);
extern "C" int BattleUnit_StartFade(int, int, int);

extern "C" int BattleUnit_FadeIf(int unit, int p1, int p2, int p3)
{
    int result = BattleUnit_CheckCond(unit, p3);
    if (result == 0) {
        return 0;
    }
    BattleUnit_StartFade(unit, ((p2 != 0) & 0xFF), p1);
    return 0;
}
