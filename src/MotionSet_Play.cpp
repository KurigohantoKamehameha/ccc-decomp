extern "C" int MotionSet_PlayFrom(int, int, int, int, int, int);

extern "C" int MotionSet_Play(int a, int b, int c, int d, int e)
{
    return MotionSet_PlayFrom(a, a, b, c, d, e);
}
