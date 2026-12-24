extern "C" int BattleState_IsSameLoop(int p0, int p1)
{
    if (p0 != 8) {
        return 0;
    }
    if (p1 != 8) {
        return 0;
    }
    return 1;
}
