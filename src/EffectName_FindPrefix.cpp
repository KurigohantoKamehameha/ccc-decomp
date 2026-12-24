struct Q16 {
    int a[4];
};
extern "C" struct Q16 D_08A1F9C4[1];

extern "C" struct Q16 *EffectName_FindPrefix(int x)
{
    unsigned i = (x >> 24) & 0xFF;
    if (i < 0x30)
        return &D_08A1F9C4[i];
    return 0;
}
