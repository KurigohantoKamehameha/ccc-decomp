extern "C" int Shadow_EndDraw(int, int, int, int);
extern "C" int ActorMgr_EndShadows(int a, int b, int c, int d)
{
    return Shadow_EndDraw(a, b, c, d);
}
