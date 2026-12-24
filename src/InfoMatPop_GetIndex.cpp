extern "C" int InfoMatPop_IdToIndex(int, int, int, int);

extern "C" int InfoMatPop_GetIndex(int a, int b, int c, int d)
{
    return InfoMatPop_IdToIndex(a, b, c, d);
}
