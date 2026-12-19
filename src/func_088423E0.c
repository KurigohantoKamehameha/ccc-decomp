typedef struct {
    char pad00[0x50];
    int mode;
    char pad54[0x48];
    int id;
    char padA0[0x6C];
    unsigned int flags;
    int count;
    char pad114[8];
    int phase;
} UnitState;

extern int func_08840100(int);
extern int func_08841B2C(UnitState *);

int func_088423E0(UnitState *unit)
{
    int result = 1;
    if (unit->flags) {
        result = (unit->flags & 4) != 0;
    } else {
        switch (unit->mode) {
        case 6: {
            int allowed = 0;
            if (func_08840100(unit->id)) {
                allowed = 1;
                if (unit->phase == 1) allowed = unit->count == 0;
            }
            result = allowed;
            break;
        }
        case 8:
        case 34:
            if (!func_08840100(unit->id)) result = 0;
            break;
        default:
            if (!func_08841B2C(unit)) result = 0;
            break;
        }
    }
    return result;
}
