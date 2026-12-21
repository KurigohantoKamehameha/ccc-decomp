struct Actor { char pad[0x14]; int kind; };
extern "C" int func_0880B5A4(Actor *);
extern "C" int func_0880B5AC(Actor *);
extern "C" int func_08813554(Actor *actor)
{
    if (!actor)
        return 0;
    if (actor->kind == 1) {
        switch (func_0880B5AC(actor)) {
        case 2:
            break;
        case 0:
        case 1:
        case 3:
        case 4:
            int one = 1;
            return one;
        default:
            one = 1;
            return one;
        }
    } else if (actor->kind == 0) {
        switch (func_0880B5A4(actor)) {
        case 0:
            return 0;
        case 1:
        case 2:
        case 3:
        case 4:
            int unit = 1;
            return unit;
        }
    }
    return 0;
}
