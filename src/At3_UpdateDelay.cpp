extern "C" int g_At3Delays[];

extern "C" void At3_UpdateDelay(int i)
{
    if (g_At3Delays[i] > 0)
        g_At3Delays[i]--;
}
