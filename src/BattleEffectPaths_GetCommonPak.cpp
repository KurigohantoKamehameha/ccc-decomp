struct S {
    char pad[0x40];
    char v[4];
};

extern "C" void *BattleEffectPaths_GetCommonPak(S *s)
{
    return s->v;
}
