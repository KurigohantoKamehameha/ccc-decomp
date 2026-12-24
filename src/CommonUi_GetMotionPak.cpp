extern "C" int g_CommonMotionPaks[1];

extern "C" int CommonUi_GetMotionPak(int i)
{
    return g_CommonMotionPaks[i];
}
