extern "C" {
#include "game/battle.h"



struct ActionDisplay {
    char pad00[0x88C];
    int active, first, second;
};

void BattleUnit_Show(BattleUnit *, int, int, int);
int Battle_HasSupportAction(Battle *);
void Battle_StartSupportAction(Battle *);
int Battle_HasExtraSkillAt(Battle *, int);
void Battle_StartExtraSkill(Battle *);
ActionDisplay *Battle_GetHud(void);
void BattleHud_HideTurnCount(ActionDisplay *);

void Battle_StartAction(Battle *state)
{
    state->actionIdx = 0;
    state->f378 = -1;
    for (int i = 0; i < 2; ++i) {
        state->f338[i] = 0;
        state->f330[i] = 0;
        BattleUnit_Show(Battle_UnitAt(state->units, i), 0, 2, 0);
    }
    state->f32C = 0;
    if (Battle_HasSupportAction(state)) {
        state->f32C |= 8;
        Battle_StartSupportAction(state);
    } else if (Battle_HasExtraSkillAt(state, state->actionIdx)) {
        state->f32C |= 0x100;
        Battle_StartExtraSkill(state);
    } else {
        state->f32C |= 1;
    }
    state->f359 = 0;
    ActionDisplay *display = Battle_GetHud();
    if (display) {
        display->active = 1;
        display->first = 0;
        display->second = 0;
        BattleHud_HideTurnCount(display);
    }
}
}
