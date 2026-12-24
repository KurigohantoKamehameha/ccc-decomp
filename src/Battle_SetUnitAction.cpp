#include "game/battle.h"
#include "game/battle_unit.h"

struct BattleUnitView : BattleUnit {
    bool Down() const { return (condFlags & 0x80) != 0; }
};

extern "C" {
int BattleState_IsSameLoop(int, int);
void BattleUnit_StartAction(BattleUnitView *, int);
void BattleUnit_UpdateScript(BattleUnitView *);
void List_ClearNoFail_0899EFF8(int *);
void List_ClearNoFail_0899F058(int *);
void List_ClearNoFail_0899F0B8(int *);
void List_ClearNoFail_0899F178(int *);
void List_ClearNoFail_0899F298(int *);
void List_ClearNoFail_0899F2F8(int *);
void List_ClearNoFail_0899F358(int *);
void List_ClearNoFail_0899F3B8(int *);
void List_ClearNoFail_0899F5F8(int *);
void List_ClearNoFail_0899F658(int *);
void List_ClearNoFail_0899F6B8(int *);
void List_ClearNoFail_0899F7D8(int *);
void List_ClearNoFail_0899F598(int *);
void List_ClearNoFail_0899F238(int *);
void List_ClearNoFail_0899F898(int *);
void List_ClearNoFail_0899F8F8(int *);
void List_ClearNoFail_0899F958(int *);
void List_ClearNoFail_0899F9B8(int *);
void List_ClearNoFail_0899FA18(int *);
}

extern "C" int Battle_SetUnitAction(Battle *battle, int i, int kind, bool effect, bool now, bool mark)
{
    bool ok = true;
    BattleUnitView *u = (BattleUnitView *)Battle_UnitAt(battle->units, i);
    int r = 0;
    if (BattleState_IsSameLoop(u->state, kind))
        ok = false;
    if (ok) {
        BattleUnit_StartAction(u, kind);
        BattleUnit_UpdateScript(u);
    }
    if (mark)
        battle->unitFlags[i] |= 1;
    if (effect) {
        if (now)
            r = 1;
        else if (!(battle->unitFlags[i] & 8))
            List_ClearNoFail_0899EFF8(&u->pendingEntries);
    }
    if (kind == 8)
        u->reactFlags |= 2;
    if ((battle->unitFlags[i] & 8) || (battle->unitFlags[i] & 0x10) || u->Down()) {
        List_ClearNoFail_0899F058(&u->cameraEvents);
        List_ClearNoFail_0899F0B8(&u->events11DC);
        List_ClearNoFail_0899F178(&u->events11E8);
        List_ClearNoFail_0899F298(&u->events11F4);
        List_ClearNoFail_0899F2F8(&u->events11F8);
        List_ClearNoFail_0899F358(&u->events11FC);
        List_ClearNoFail_0899F3B8(&u->events1200);
        List_ClearNoFail_0899F5F8(&u->events1218);
        List_ClearNoFail_0899F658(&u->events121C);
        List_ClearNoFail_0899F6B8(&u->events1220);
        List_ClearNoFail_0899F7D8(&u->events122C);
        List_ClearNoFail_0899F598(&u->events1214);
        List_ClearNoFail_0899F238(&u->effectEvents);
        List_ClearNoFail_0899F898(&u->events1234);
        List_ClearNoFail_0899F8F8(&u->events1238);
        List_ClearNoFail_0899F958(&u->events123C);
        List_ClearNoFail_0899F9B8(&u->textEvents);
        List_ClearNoFail_0899FA18(&u->events1244);
        if (!u->Down())
            List_ClearNoFail_0899F598(&u->events1214);
    }
    return r;
}
