struct S {
    char pad[0x3A0];
    int v;
};

extern "C" int BattleEffectLoader_GetBaseFieldSlot(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
