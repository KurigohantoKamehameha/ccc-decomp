#ifndef GAME_BATTLE_EVENT_FUNCS_H
#define GAME_BATTLE_EVENT_FUNCS_H

typedef struct EventState EventState;

#ifdef __cplusplus
extern "C" {
#endif
void BattleEvent_UpdateDisplay(EventState *state, unsigned char submit);
#ifdef __cplusplus
}
#endif

#endif
