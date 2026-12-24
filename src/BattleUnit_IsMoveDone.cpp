#include "game/battle_unit.h"
#include "game/battle_unit_funcs.h"

extern "C" {
extern int CharaId_HasAdvanceCam(int);
extern int CharaId_HasReturnCam(int);

int BattleUnit_IsMoveDone(BattleUnit *unit)
{
    int result = 0;
    switch (unit->state) {
    case 1:
        if (!CharaId_HasAdvanceCam(unit->kind) && unit->moveLength >= unit->moveTime)
            result = 1;
        break;
    case 2:
        if (!CharaId_HasReturnCam(unit->kind) && unit->moveLength >= unit->moveTime)
            result = 1;
        break;
    }
    return result;
}
}
