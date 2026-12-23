struct S { char p[0x17C]; union { int n; unsigned int u; }; };
extern "C" void BattleUnit_DeleteEffects(S *, int);
extern "C" void BattleUnit_TickStun(S *s, unsigned char all)
{
    int r = 0;
    if (s->n > 0) {
        r = 1;
        s->u--;
        if (all)
            s->n = 0;
    }
    if (r && s->n == 0)
        BattleUnit_DeleteEffects(s, 4);
}
