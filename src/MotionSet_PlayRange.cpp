extern "C" int MotionSet_PlayRangeFrom(int, int, int, int, int, int, int);

extern "C" int MotionSet_PlayRange(int a, int b, int c, int d, int e, int f)
{
    return MotionSet_PlayRangeFrom(a, a, b, c, d, e, f);
}
