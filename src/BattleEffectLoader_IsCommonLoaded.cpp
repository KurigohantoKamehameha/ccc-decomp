struct S {
    char pad[0x3AC];
    unsigned char v;
};

extern "C" unsigned char BattleEffectLoader_IsCommonLoaded(S *s)
{
    return s->v;
}
