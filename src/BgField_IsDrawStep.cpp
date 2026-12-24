extern "C" int Game_IsCatchUpStep(int, int, int, int);

extern "C" int BgField_IsDrawStep(int a, int b, int c, int d)
{
    if (!Game_IsCatchUpStep(a, b, c, d))
        return 1;
    return 0;
}
