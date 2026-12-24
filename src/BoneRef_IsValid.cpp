struct S1;

struct S1 {
    int model;
};

extern "C" int BoneRef_IsValid(void *p0Arg)
{
    S1 *p0 = (S1 *)p0Arg;
    if (p0 == 0) {
        return 0;
    }
    if (p0->model == 0) {
        return 0;
    }
    return 0x1;
}
