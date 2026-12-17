#include "game/actor_effects.h"

int CharaId_Kind(void *);
int func_088270A0(AttackOwner *);
int func_08827128(AttackOwner *);
int func_08826B4C(AttackOwner *);
int func_08826BC0(AttackOwner *);
int func_088287B0(AttackOwner *, int, int, int, int, int);
void func_088272C4(AttackOwner *, int);
void func_08826DDC(AttackOwner *, int);

int func_0880AB64(AttackOwner *actor, int kind, int amount, int parameter)
{
    int change = 0;
    switch (kind) {
    case 0:
    case 1:
        if (CharaId_Kind(actor->identity) == 0) {
            int current = func_088270A0(actor);
            int maximum = func_08827128(actor);
            change = func_088287B0(actor, kind, parameter, amount, current, maximum);
            func_088272C4(actor, change);
        } else {
            int current = func_08826B4C(actor);
            int maximum = func_08826BC0(actor);
            change = func_088287B0(actor, kind, parameter, amount, current, maximum);
            func_08826DDC(actor, change);
        }
        break;
    case 13:
    case 29:
        if (CharaId_Kind(actor->identity) == 0) {
            int current = func_088270A0(actor);
            int maximum = func_08827128(actor);
            change = (int)(0u - func_088287B0(actor, kind, parameter, amount, current, maximum));
            func_088272C4(actor, change);
        } else {
            int current = func_08826B4C(actor);
            int maximum = func_08826BC0(actor);
            change = (int)(0u - func_088287B0(actor, kind, parameter, amount, current, maximum));
            func_08826DDC(actor, change);
        }
        break;
    case 2:
    case 3:
        {
            int current = func_088270A0(actor);
            int maximum = func_08827128(actor);
            change = func_088287B0(actor, kind, parameter, amount, current, maximum);
            func_088272C4(actor, change);
        }
        break;
    case 4:
    case 5:
        if (CharaId_Kind(actor->identity) != 0) {
            int current = func_08826B4C(actor);
            int maximum = func_08826BC0(actor);
            change = func_088287B0(actor, kind, parameter, amount, current, maximum);
            func_08826DDC(actor, change);
        }
        {
            int current = func_088270A0(actor);
            int maximum = func_08827128(actor);
            change = func_088287B0(actor, kind, parameter, amount, current, maximum);
            func_088272C4(actor, change);
        }
        break;
    }
    return change;
}
