struct S {
    char pad[0x3A0];
    int v;
};

extern "C" void BattleEffectLoader_SetBaseFieldSlot(void *sArg, int x, int arg2)
{
    S *s = (S *)sArg;
    s->v = x;
}
