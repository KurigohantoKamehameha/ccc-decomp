extern "C" int g_HuntingGet;

extern "C" int HuntingGet_IsOpen(void)
{
    return g_HuntingGet != 0;
}
