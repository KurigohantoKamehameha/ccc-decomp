struct S {
    char pad[0x3A0];
    int v;
};

extern "C" int BattleEffectLoader_GetBaseFieldSlot(S *s)
{
    return s->v;
}
