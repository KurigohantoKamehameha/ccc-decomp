extern "C" int g_Beginning;

extern "C" int Beginning_IsOpen(void)
{
    return g_Beginning != 0;
}
