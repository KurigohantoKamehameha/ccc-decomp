extern "C" int Osioki_Close(int, int, int, int);

extern "C" int Osioki_Finish(int a, int b, int c, int d)
{
    return Osioki_Close(a, b, c, d);
}
