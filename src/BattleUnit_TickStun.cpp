struct S {
    char p[0x17C];

    union {
        int n;
        unsigned int u;
    };
};

extern "C" void BattleUnit_DeleteEffects(S *, int);

extern "C" void BattleUnit_TickStun(S *unit, unsigned char all)
{
    int r = 0;
    if (unit->n > 0) {
        r = 1;
        unit->u--;
        if (all)
            unit->n = 0;
    }
    if (r && unit->n == 0)
        BattleUnit_DeleteEffects(unit, 4);
}
