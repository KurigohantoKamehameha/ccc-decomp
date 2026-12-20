struct Unit {
    char pad[0x158];
    unsigned mask;
    int kind[4];
    int time[4];

    bool active(int i) const { return (mask & (1u << i)) != 0; }
};

extern "C" int func_0886C54C(int, unsigned char);

extern "C" void func_0886D08C(Unit *unit, unsigned char phase)
{
    if (!unit->mask) return;
    for (int i = 0; i < 4; ++i) {
        if (unit->active(i)) {
            int tick = func_0886C54C(unit->kind[i], phase);
            int expired = 0;
            if (tick && unit->kind[i] != 3 && --unit->time[i] < 0)
                expired = 1;
            if (expired) {
                unit->mask &= ~(1u << i);
                unit->time[i] = 0;
                unit->kind[i] = 0;
            }
        }
    }
}
