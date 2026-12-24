extern "C" unsigned char g_At3Finished[];

extern "C" unsigned char At3_IsFinished(int i)
{
    return g_At3Finished[i];
}
