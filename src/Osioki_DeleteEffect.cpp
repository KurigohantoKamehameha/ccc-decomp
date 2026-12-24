struct S1 {
    char pad0[0x92C];
    int effect;
};

extern "C" int Effect_RequestEnd(int);

extern "C" void Osioki_DeleteEffect(S1 *p0)
{
    if (p0->effect == 0) {
        return;
    }
    Effect_RequestEnd(p0->effect);
    p0->effect = 0;
}
