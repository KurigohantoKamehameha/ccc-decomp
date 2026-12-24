extern "C" int Battle_HasFoeCharaFlag(int, int, int, int);

extern "C" int Battle_DrawPhase4(int a, int b, int c, int d)
{
    return Battle_HasFoeCharaFlag(a, b, c, d);
}
