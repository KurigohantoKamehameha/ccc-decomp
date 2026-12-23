#include "game/battle.h"

extern int func_088423E0(void *), func_0884F118(Battle *, void *);
extern void func_08857ABC(void *, void *, void *);
extern int Battle_HasRevive(Battle *), func_08838304(Battle *), func_0883B864(Battle *);
extern void Battle_StartRevive(Battle *), func_08838358(Battle *);
int func_08838CCC(Battle *b)
{
    int result = 0;
    void **units = b->units;
    if (func_088423E0(units[1]) && !func_0884F118(b, 0)) {
        func_08857ABC(b->hud, 0, 0);
        b->f32C &= ~0x40u;
        if (Battle_HasRevive(b)) {
            b->f32C |= 0x20;
            Battle_StartRevive(b);
        } else if (func_08838304(b)) {
            b->f32C |= 0x10;
            func_08838358(b);
        } else {
            result = func_0883B864(b);
        }
    }
    return result;
}
