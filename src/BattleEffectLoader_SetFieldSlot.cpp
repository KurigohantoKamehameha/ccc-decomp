struct S {
    char pad[0x39C];
    int v;
};

extern "C" void BattleEffectLoader_SetFieldSlot(void *sArg, int x, int arg2)
{
    S *s = (S *)sArg;
    s->v = x;
}
