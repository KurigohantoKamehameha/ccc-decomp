extern "C" void MotionPak_Release(int);

extern "C" void CharaData_ReleaseMotionPak(void *o, int a)
{
    MotionPak_Release(a);
}
