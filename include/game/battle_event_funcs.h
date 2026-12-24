#ifndef GAME_BATTLE_EVENT_FUNCS_H
#define GAME_BATTLE_EVENT_FUNCS_H

struct EventState;

extern "C" {
void BattleEvent_UpdateDisplay(EventState *state, unsigned char submit);
}

#endif
