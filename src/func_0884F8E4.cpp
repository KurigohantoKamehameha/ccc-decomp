extern "C" {

#include "game/battle.h"

extern void func_088669A4(BattleUnit *);
extern void func_08866F78(BattleUnit *);
extern void func_08867284(BattleUnit *);
extern void func_0886756C(BattleUnit *);
extern void func_08867824(BattleUnit *);
extern void func_0886804C(BattleUnit *);
extern void func_08868324(BattleUnit *);
extern void func_088685EC(BattleUnit *);
extern void func_08868850(BattleUnit *);
extern void func_08868ABC(BattleUnit *);
extern void func_08868D54(BattleUnit *);
extern void func_08868FCC(BattleUnit *);
extern void func_08869228(BattleUnit *);
extern void func_088694A4(BattleUnit *);
extern void func_0886986C(BattleUnit *);
extern void func_08869DC8(BattleUnit *);
extern void func_0886A15C(BattleUnit *);
extern void func_0886A44C(BattleUnit *);
extern void func_0886A780(BattleUnit *);
extern void func_0886A9E4(BattleUnit *);
extern void func_0886AC7C(BattleUnit *);
extern void func_0886B4E8(BattleUnit *);
extern void func_0886B780(BattleUnit *);
extern void func_0886BA10(BattleUnit *);
extern void func_0886BCDC(BattleUnit *);
extern void func_0886BF7C(BattleUnit *);
extern void func_0886C1CC(BattleUnit *);

typedef struct { BattleUnit *unit; BattleUnit **slots; int index; } UnitStep;
void func_0884F8E4(Battle *battle)
{
    int index = 0;
    unsigned short inRange = 1;
    BattleUnit **slots = battle->units;
    do {
        BattleUnit *unit = (index < 0 || !inRange) ? 0 : *slots;
        if (unit) {
            UnitStep saved;
            saved.index = index;
            saved.slots = slots;
            saved.unit = unit;
            func_088669A4(saved.unit);
            func_08866F78(saved.unit);
            func_08867284(saved.unit);
            func_0886756C(saved.unit);
            func_08867824(saved.unit);
            func_0886C1CC(saved.unit);
            func_0886804C(saved.unit);
            func_08868324(saved.unit);
            func_088685EC(saved.unit);
            func_08868850(saved.unit);
            func_08868ABC(saved.unit);
            func_08868D54(saved.unit);
            func_08868FCC(saved.unit);
            func_08869228(saved.unit);
            func_088694A4(saved.unit);
            func_0886986C((&saved)->unit);
            func_08869DC8((&saved)->unit);
            func_0886A15C((&saved)->unit);
            func_0886A44C((&saved)->unit);
            func_0886A780((&saved)->unit);
            func_0886A9E4((&saved)->unit);
            func_0886AC7C((&saved)->unit);
            func_0886B4E8((&saved)->unit);
            func_0886B780((&saved)->unit);
            func_0886BA10(saved.unit);
            UnitStep *savedPtr = &saved;
            func_0886BCDC((savedPtr)->unit);
            func_0886BF7C((&saved)->unit);
            slots = saved.slots;
            index = (&saved)->index;
        }
        index += 1;
        slots += 1;
        inRange = index < 4;
    } while (inRange);
}

}
