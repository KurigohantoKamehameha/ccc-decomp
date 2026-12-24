extern "C" int DemoScene_Close(int, int, int, int);

extern "C" int DemoState_Close(int a, int b, int c, int d)
{
    return DemoScene_Close(a, b, c, d);
}
