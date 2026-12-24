struct S {
    char p[0x17C];

    union {
        int n;
        unsigned int u;
    };
};

extern "C" void BattleUnit_DeleteEffects(S *, int);

extern "C" void BattleUnit_TickStun(void *unit, unsigned char all)
{
    int r = 0;
    if (((S *)unit)->n > 0) {
        r = 1;
        ((S *)unit)->u--;
        if (all)
            ((S *)unit)->n = 0;
    }
    if (r && ((S *)unit)->n == 0)
        BattleUnit_DeleteEffects((S *)unit, 4);
}
