#include "game/battle_unit.h"

extern int CharaId_HasAdvanceCam(int);
extern int CharaId_HasReturnCam(int);
int BattleUnit_IsMoveDone(BattleUnit *u)
{
    int result = 0;
    switch (u->state) {
    case 1:
        if (!CharaId_HasAdvanceCam(u->kind) && u->moveLength >= u->moveTime)
            result = 1;
        break;
    case 2:
        if (!CharaId_HasReturnCam(u->kind) && u->moveLength >= u->moveTime)
            result = 1;
        break;
    }
    return result;
}
