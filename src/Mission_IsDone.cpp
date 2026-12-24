extern "C" unsigned int g_Mission;

extern "C" int Mission_IsDone(void)
{
    return g_Mission < 1;
}
