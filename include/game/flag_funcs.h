#ifndef GAME_FLAG_FUNCS_H
#define GAME_FLAG_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int Flag_Get(int id);
int Flag_GetAreaFloor(int area);
int Flag_GetDoor(int id);
int Flag_GetFloorObject(int index);
int Flag_GetJinakoDoor(int index);
int Flag_GetObject(int index);
int Flag_GetRareTreasure(int index);
int Flag_GetShield(int index);
int Flag_GetShieldLv1(int index);
int Flag_GetShieldLv2(int index);
int Flag_GetShieldLv3(int index);
int Flag_GetSwitch(int index);
int Flag_GetTreasure(int index);
void Flag_Set(int id, int enabled);
void Flag_SetAreaFloor(int area, int enabled);
void Flag_SetDoor(int index, int enabled);
void Flag_SetFloorObject(int index, int enabled);
void Flag_SetFloorObjectInArea(int area, int index, int enabled);
void Flag_SetJinakoDoor(int index, int enabled);
void Flag_SetJinakoDoorInArea(int area, int index, int enabled);
void Flag_SetObjTaken(int index, int unused);
void Flag_SetObject(int index, int enabled);
void Flag_SetRareTreasure(int index);
void Flag_SetShield(int index, int enabled);
void Flag_SetShieldInArea(int area, int index, int enabled);
void Flag_SetShieldLv1(int index, int enabled);
void Flag_SetShieldLv2(int index, int enabled);
void Flag_SetShieldLv3(int index, int enabled);
void Flag_SetSwitch(int index, int enabled);
void Flag_SetTreasure(int index);
void Flag_Split(unsigned int id, int *index, int *bit);
#ifdef __cplusplus
}
#endif

#endif
