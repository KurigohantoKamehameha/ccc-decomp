#ifndef GAME_BATTLE_PROP_FUNCS_H
#define GAME_BATTLE_PROP_FUNCS_H

#include "game/ref.h"
#include "game/addr.h"
#include "game/bool.h"

typedef struct BattleProp BattleProp;

#ifdef __cplusplus
extern "C" {
#endif
BattleProp *BattleProp_Ctor(BattleProp *prop);
void BattleProp_Draw(BattleProp *prop);
void BattleProp_Dtor(void *p, int flag);
void BattleProp_FreeModel(BattleProp *prop);
void BattleProp_FreeMotions(BattleProp *prop);
int BattleProp_IsMotionDone(BattleProp *prop);
int BattleProp_LoadModel(BattleProp *prop, Addr name, float speed);
int BattleProp_LoadMotions(BattleProp *prop, const char *file);
int BattleProp_LoadUvAnim(BattleProp *prop, Addr file);
void BattleProp_PlayMotion(BattleProp *prop, int motion, bool loop);
void BattleProp_PlayNextMotion(BattleProp *prop, int motion, bool loop);
void BattleProp_ResetMotion(REF(BattleProp) *battleProp);
void BattleProp_SetMotionFlag(BattleProp *prop, unsigned char paused);
void BattleProp_SetVisible(BattleProp *prop, unsigned char visible);
void BattleProp_Update(BattleProp *prop);
#ifdef __cplusplus
}
#endif

#endif
