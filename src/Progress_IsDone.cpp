extern "C" int g_Progress;

extern "C" int Progress_IsDone(void)
{
    if (g_Progress != 0) {
        return 0;
    }
    return 1;
}
