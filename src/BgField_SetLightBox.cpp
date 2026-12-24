struct S1;

struct S1 {
    char pad0[0xA0];
    int lightBox;
};

extern "C" S1 *BgField_Get();

extern "C" void BgField_SetLightBox(int p0)
{
    S1 *r0 = BgField_Get();
    if (r0 != 0) {
        r0->lightBox = p0;
        return;
    }
    return;
}
