struct P {
    char pad[0x50];
    int f;
};
extern "C" struct P *g_AreaRoute;

extern "C" int AreaRoute_IsFinished(void)
{
    if (g_AreaRoute == 0)
        return 1;
    if (g_AreaRoute->f >= 11)
        return 1;
    return 0;
}
