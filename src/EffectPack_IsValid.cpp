struct S1;

struct S1 {
    char pad0[0x4];
    unsigned short version;
};

extern "C" int EffectPack_IsMagicValid(S1 *);

extern "C" int EffectPack_IsValid(int p0, S1 *p1)
{
    if (p1 == 0) {
        return 0;
    }
    int r0 = EffectPack_IsMagicValid(p1);
    if (r0 == 0) {
        return 0;
    }
    if (p1->version != 0x64) {
        return 0;
    }
    return 0x1;
}
