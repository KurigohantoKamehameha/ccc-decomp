extern "C" int g_Osioki;
extern "C" int Osioki_IsHpMotionDone(int);

extern "C" int Osioki_IsMotionDone(void)
{
    if (!(g_Osioki != 0)) {
        return 1;
    }
    int result = Osioki_IsHpMotionDone(g_Osioki);
    return result;
}
