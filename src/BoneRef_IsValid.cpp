struct S1;

struct S1 {
    int model;
};

extern "C" int BoneRef_IsValid(S1 *p0)
{
    if (p0 == 0) {
        return 0;
    }
    if (p0->model == 0) {
        return 0;
    }
    return 0x1;
}
