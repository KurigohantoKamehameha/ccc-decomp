extern "C" int g_Tutorial;
extern "C" int Tutorial_IsReady(int);

extern "C" int Tutorial_IsLoaded(void)
{
    if (g_Tutorial != 0) {
        int result = Tutorial_IsReady(g_Tutorial);
        return (result & 0xFF);
    }
    return 1;
}
