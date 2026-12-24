struct S {
    char pad[0xC0];
    char v[4];
};

extern "C" void *BattleEffectPaths_GetVsPak(S *s)
{
    return s->v;
}
