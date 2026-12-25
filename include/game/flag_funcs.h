#ifndef GAME_FLAG_FUNCS_H
#define GAME_FLAG_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
int Flag_Get(int id);
int Flag_GetAreaFloor(int area);
int Flag_GetDoor(int id);
int Flag_GetFloorObject(int p0);
int Flag_GetJinakoDoor(int arg0);
int Flag_GetObject(void *sArg);
int Flag_GetRareTreasure(int id);
int Flag_GetShield(int arg0);
int Flag_GetShieldLv1(int arg0);
int Flag_GetShieldLv2(int arg0);
int Flag_GetShieldLv3(int arg0);
int Flag_GetSwitch(int arg0);
int Flag_GetTreasure(int arg0);
void Flag_Set(int id, int enabled);
void Flag_SetAreaFloor(int area, int enabled);
void Flag_SetDoor(int arg0, int enabled);
void Flag_SetFloorObject(int p0, int enabled);
void Flag_SetFloorObjectInArea(int p0, int p1, int enabled);
void Flag_SetJinakoDoor(int arg0, int enabled);
void Flag_SetJinakoDoorInArea(void *a, int b, int enabled);
void Flag_SetObjTaken(int arg0, int arg1);
void Flag_SetObject(void *sArg, int enabled);
void Flag_SetRareTreasure(int arg0);
void Flag_SetShield(int arg0, int enabled);
void Flag_SetShieldInArea(int arg0, int arg1, int enabled);
void Flag_SetShieldLv1(int arg0, int enabled);
void Flag_SetShieldLv2(int arg0, int enabled);
void Flag_SetShieldLv3(int arg0, int enabled);
void Flag_SetSwitch(int arg0, int enabled);
void Flag_SetTreasure(int arg0);
void Flag_Split(unsigned int a, int *q, int *r);
#ifdef __cplusplus
}
#endif

#endif
