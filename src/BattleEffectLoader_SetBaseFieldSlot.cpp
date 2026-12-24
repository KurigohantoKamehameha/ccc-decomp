struct S {
    char pad[0x3A0];
    int v;
};

extern "C" void BattleEffectLoader_SetBaseFieldSlot(S *s, int x)
{
    s->v = x;
}
