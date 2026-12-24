extern "C" int At3_GetState(int, int, int, int);

extern "C" int Sound_GetAt3State(int a, int b, int c, int d)
{
    return At3_GetState(a, b, c, d);
}
