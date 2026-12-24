extern "C" unsigned int g_DayEnd;

extern "C" int DayEnd_IsDone(void)
{
    return g_DayEnd < 1;
}
