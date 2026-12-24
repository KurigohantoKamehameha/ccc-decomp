struct S {
    char pad[0x39C];
    int v;
};

extern "C" int BattleEffectLoader_GetFieldSlot(S *s)
{
    return s->v;
}
