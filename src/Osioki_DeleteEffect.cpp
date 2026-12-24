struct Osioki;
struct S1 {
    char pad0[0x92C];
    int effect;
};

extern "C" int Effect_RequestEnd(int);

extern "C" void Osioki_DeleteEffect(Osioki *osioki)
{
    S1 *p0 = (S1 *)osioki;
    if (p0->effect == 0) {
        return;
    }
    Effect_RequestEnd(p0->effect);
    p0->effect = 0;
}
