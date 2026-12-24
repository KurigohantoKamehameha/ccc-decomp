extern "C" int Osioki_Close(int, int, int, int);

extern "C" void Osioki_Finish(int a, int b, int c, int d)
{
    Osioki_Close(a, b, c, d);
}
