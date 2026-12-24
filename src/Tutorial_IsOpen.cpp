extern "C" int g_Tutorial;

extern "C" int Tutorial_IsOpen(void)
{
    return g_Tutorial != 0;
}
