#include "game/battle_movement.h"

extern "C" {
struct PlacedUnit : MovingUnit {
    char pad140[0x1249 - sizeof(MovingUnit)];
    unsigned char ready;
};

void func_0884D7F4(Battle *, int, UnitPosition *);
void func_08841F10(BattleUnit *, int, int);
void func_08810A1C(void *);
void func_08845964(BattleUnit *);

void func_0884FA20(Battle *battle, int mode)
{
    UnitPosition positions[4];
    func_0884D7F4(battle, mode, positions);
    for (int i = 0; i < 4; ++i) {
        PlacedUnit *unit = (PlacedUnit *)Battle_UnitAt(battle->units, i);
        if (unit) {
            unit->position = positions[i];
            func_08841F10(unit, 1, 1);
            int actor = unit->id;
            if (actor) {
                func_08810A1C((char *)actor + 0x630);
                unit->ready = 1;
            }
        }
    }
    for (int i = 0; i < 4; ++i) {
        BattleUnit *unit = Battle_UnitAt(battle->units, i);
        if (unit) func_08845964(unit);
    }
}
}
