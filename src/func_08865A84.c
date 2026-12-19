#include "game/battle.h"
#include "game/actor.h"

typedef struct {
    Actor *actor;
    char pad04[0x10];
    int side;
    char pad18[0x1144 - 0x18];
    int count;
} SkillState;

extern int func_0883CD00(void);
extern short SkillData_Get26(int);
extern float func_08826FE4(Actor *);

int func_08865A84(SkillState *state, int skill, int slot)
{
    Battle *battle = Battle_Get();
    if (!battle) return 0;
    int allowed = 0;
    int phase = func_0883CD00();
    switch (SkillData_Get26(skill)) {
    case -1: case 0: case 1: case 2: case 11: case 12:
        allowed = 1;
        break;
    case 3:
        if (phase == 1) allowed = 1;
        break;
    case 4:
        if (state->count >= 2) allowed = 1;
        break;
    case 5:
        if (state->count >= 1) allowed = 1;
        break;
    case 6:
        if (state->count >= 3) allowed = 1;
        break;
    case 7:
        if (state->count >= 5) allowed = 1;
        break;
    case 8:
        if (func_08826FE4(state->actor) <= 30.0f) allowed = 1;
        break;
    case 9:
        if (slot >= 0) {
            BattleSide *sides = battle->side;
            unsigned char *flags = (unsigned char *)sides[state->side].padC1;
            if (flags[slot]) allowed = 1;
            else {
                int *actions = battle->actions;
                if (actions[slot] == 2) allowed = 1;
            }
        }
        break;
    case 10:
        if (state->side == 0) {
            if (phase == 1) allowed = 1;
        } else if (state->side == 1 && phase == 2) {
            allowed = 1;
        }
        break;
    }
    return allowed;
}
