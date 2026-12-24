struct S {
    char pad[0x39C];
    int v;
};

extern "C" int BattleEffectLoader_GetFieldSlot(void *sArg)
{
    S *s = (S *)sArg;
    return s->v;
}
