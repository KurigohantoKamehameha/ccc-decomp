struct MotionSet;
extern "C" int MotionSet_PlayRangeFrom(int, int, int, int, int, int, int);

extern "C" void MotionSet_PlayRange(
    MotionSet *motionSet, int b, int c, int d, int e, int f, float arg6, float arg7, float arg8, float arg9)
{
    MotionSet_PlayRangeFrom((int)motionSet, (int)motionSet, b, c, d, e, f);
}
