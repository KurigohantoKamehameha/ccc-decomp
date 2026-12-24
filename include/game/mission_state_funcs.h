#ifndef GAME_MISSION_STATE_FUNCS_H
#define GAME_MISSION_STATE_FUNCS_H

typedef struct ScreenState ScreenState;

#ifdef __cplusplus
extern "C" {
#endif
ScreenState *MissionState_Ctor(ScreenState *screenState);
void MissionState_Dtor(void *p, int flag);
#ifdef __cplusplus
}
#endif

#endif
