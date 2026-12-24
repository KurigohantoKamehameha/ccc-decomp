extern "C" int DemoScene_UpdateOpen(int, int, int, int);

extern "C" int DemoState_UpdateOpen(int a, int b, int c, int d)
{
    if (DemoScene_UpdateOpen(a, b, c, d))
        return 1;
    return 0;
}
