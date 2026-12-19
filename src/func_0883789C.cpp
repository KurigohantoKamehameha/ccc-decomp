extern "C" {
#include "game/battle.h"

struct ActionState {
    char pad00[0xF4];
    BattleUnit *units[4];
    char pad104[0x324 - 0x104];
    int actionIndex, f328;
    unsigned flags;
    int first[2], second[2];
    char pad340[0x19];
    unsigned char f359;
    char pad35A[0x1E];
    int selected;
};

struct ActionDisplay {
    char pad00[0x88C];
    int active, first, second;
};

void func_088673F8(BattleUnit *, int, int, int);
int func_08838020(ActionState *);
void func_0883B434(ActionState *);
int func_0884DFA4(ActionState *, int);
void func_08838DA4(ActionState *);
ActionDisplay *func_0884C694(void);
void func_08857F70(ActionDisplay *);

void func_0883789C(ActionState *state)
{
    state->actionIndex = 0;
    state->selected = -1;
    for (int i = 0; i < 2; ++i) {
        state->second[i] = 0;
        state->first[i] = 0;
        func_088673F8(Battle_UnitAt(state->units, i), 0, 2, 0);
    }
    state->flags = 0;
    if (func_08838020(state)) {
        state->flags |= 8;
        func_0883B434(state);
    } else if (func_0884DFA4(state, state->actionIndex)) {
        state->flags |= 0x100;
        func_08838DA4(state);
    } else {
        state->flags |= 1;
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
