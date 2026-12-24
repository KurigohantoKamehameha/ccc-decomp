extern "C" int g_InfoMatPop;

extern "C" int InfoMatPop_IsOpen(void)
{
    return g_InfoMatPop != 0;
}
