struct S {
    char pad[0x39C];
    int v;
};

extern "C" void BattleEffectLoader_SetFieldSlot(S *s, int x)
{
    s->v = x;
}
