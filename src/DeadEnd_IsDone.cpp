extern "C" int g_DeadEnd;

extern "C" int DeadEnd_IsDone(void)
{
    if (g_DeadEnd != 0) {
        return 0;
    }
    return 1;
}
