extern "C" int g_At3States[];

extern "C" int At3_GetState(int i)
{
    return g_At3States[i];
}
