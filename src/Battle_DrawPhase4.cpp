extern "C" int Battle_HasFoeCharaFlag(int, int);

extern "C" int Battle_DrawPhase4(int a, int b)
{
    return Battle_HasFoeCharaFlag(a, b);
}
