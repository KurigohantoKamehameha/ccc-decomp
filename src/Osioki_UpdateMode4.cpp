struct Osioki;
extern "C" int Osioki_UpdateOneChoice(int, int, int, int);

extern "C" void Osioki_UpdateMode4(Osioki *screen, int b, int c, int d)
{
    Osioki_UpdateOneChoice((int)screen, b, c, d);
}
