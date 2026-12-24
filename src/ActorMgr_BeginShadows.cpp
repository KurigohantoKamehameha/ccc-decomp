extern "C" int Shadow_BeginDraw(int, int, int, int);
extern "C" int ActorMgr_BeginShadows(int a, int b, int c, int d)
{
    return Shadow_BeginDraw(a, b, c, d);
}
