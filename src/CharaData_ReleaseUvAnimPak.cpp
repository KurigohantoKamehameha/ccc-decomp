extern "C" void UvAnimPak_Release(int);

extern "C" void CharaData_ReleaseUvAnimPak(void *o, int a)
{
    UvAnimPak_Release(a);
}
