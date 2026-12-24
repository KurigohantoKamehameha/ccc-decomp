extern "C" int g_At3Positions[];
extern "C" int At3_IsValidChannel(int);

extern "C" int Sound_GetStopTimeAt3(int i)
{
    int r = 0;
    if (At3_IsValidChannel(i))
        r = g_At3Positions[i];
    return r;
}
