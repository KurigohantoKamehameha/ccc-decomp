#ifndef GAME_MISSION_STATE_FUNCS_H
#define GAME_MISSION_STATE_FUNCS_H

struct ScreenState;

extern "C" {
ScreenState *MissionState_Ctor(ScreenState *screenState);
void MissionState_Dtor(void *p, int flag);
}

#endif
