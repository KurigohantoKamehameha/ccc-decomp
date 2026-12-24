extern "C" int g_Advice;

extern "C" int Advice_IsDone(void)
{
    if (g_Advice != 0) {
        return 0;
    }
    return 1;
}
