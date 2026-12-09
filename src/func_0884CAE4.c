typedef struct {
    char pad[0x50];
    int mode;
} Unit;

typedef struct {
    char pad[0xDC];
    int mode;
    char gap[0x10];
    unsigned int flags;
    Unit *units[4];
} Battle;

extern int func_08841D30(Unit *unit);
extern int func_088423E0(Unit *unit);

int func_0884CAE4(Battle *battle)
{
    int result = 0;
    int mode = 6;
    unsigned int flags = battle->flags;
    battle->mode = mode;

    if (flags & 1) {
        int total = 0;
        unsigned int ready = 0;
        int i = 0;
        Unit **slot = battle->units;

        do {
            Unit *unit = i < 0 || i >= 4 ? 0 : *slot;
            if (func_08841D30(unit)) {
                ++total;
                unit = i < 0 || i >= 4 ? 0 : *slot;
                if (unit->mode == mode && func_088423E0(i < 0 || i >= 4 ? 0 : *slot)) {
                    ++ready;
                }
            }
            ++i;
            ++slot;
        } while (i < 2);

        if (total == ready) {
            result = 1;
        }
    } else {
        result = 1;
    }
    return result;
}
