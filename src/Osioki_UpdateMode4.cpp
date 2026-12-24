extern "C" int Osioki_UpdateOneChoice(int, int, int, int);

extern "C" int Osioki_UpdateMode4(int screen, int b, int c, int d)
{
    return Osioki_UpdateOneChoice(screen, b, c, d);
}
