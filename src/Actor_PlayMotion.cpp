extern "C" int Actor_PlayMotionOf(int, int, int, int);
extern "C" int Actor_PlayMotion(int p0, int p1, int mode)
{
    int result = Actor_PlayMotionOf(p0, p0, p1, mode);
    return result;
}
