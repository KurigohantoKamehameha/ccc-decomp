extern "C" int Game_IsCatchUpStep();

extern "C" int BgField_IsDrawStep(void)
{
    if (!Game_IsCatchUpStep())
        return 1;
    return 0;
}
