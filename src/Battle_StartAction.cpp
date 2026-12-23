extern "C" {
#include "game/battle.h"



struct ActionDisplay {
    char pad00[0x88C];
    int active, first, second;
};

void func_088673F8(BattleUnit *, int, int, int);
int Battle_HasSupportAction(Battle *);
void func_0883B434(Battle *);
int func_0884DFA4(Battle *, int);
void func_08838DA4(Battle *);
ActionDisplay *func_0884C694(void);
void func_08857F70(ActionDisplay *);

void Battle_StartAction(Battle *state)
{
    state->actionIdx = 0;
    state->f378 = -1;
    for (int i = 0; i < 2; ++i) {
        state->f338[i] = 0;
        state->f330[i] = 0;
        func_088673F8(Battle_UnitAt(state->units, i), 0, 2, 0);
    }
    state->f32C = 0;
    if (Battle_HasSupportAction(state)) {
        state->f32C |= 8;
        func_0883B434(state);
    } else if (func_0884DFA4(state, state->actionIdx)) {
        state->f32C |= 0x100;
        func_08838DA4(state);
    } else {
        state->f32C |= 1;
    }
    state->f359 = 0;
    ActionDisplay *display = func_0884C694();
    if (display) {
        display->active = 1;
        display->first = 0;
        display->second = 0;
        func_08857F70(display);
    }
}
}
