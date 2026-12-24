struct S {
    char pad[0x40];
    char v[4];
};

extern "C" const char *BattleEffectPaths_GetCommonPak(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
