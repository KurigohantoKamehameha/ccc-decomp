extern "C" {
#include "game/battle.h"

int func_0884B8CC(int);
int func_08833398(int);
int func_088285D0(int, int, int, int);
int func_088251EC(int, int, int);

int func_088343BC(Battle *battle, int side, int slot)
{
    if (slot < 0 || slot >= 6) return 0;
    int command = battle->side[side].cmd[slot];
    int result = 0;
    if (func_0884B8CC(command) && !battle->side[side].f42[slot]) {
        int action = func_08833398(command);
        if (action != -1) {
            BattleUnit *unit = Battle_UnitAt(battle->units, side);
            int actor = (int)unit->actor;
            int value = func_088285D0(actor, action, 1, 0);
            result = func_088251EC(value, actor, 0);
        }
    }
    return result;
}
}
