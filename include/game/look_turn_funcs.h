#ifndef GAME_LOOK_TURN_FUNCS_H
#define GAME_LOOK_TURN_FUNCS_H

#include "game/bool.h"

typedef struct MotionAxis MotionAxis;

#ifdef __cplusplus
extern "C" {
#endif
MotionAxis *LookTurn_Ctor(MotionAxis *axis);
float LookTurn_Ease(MotionAxis *axis);
void LookTurn_EasePitch(MotionAxis *axis, int dir, unsigned char enabled);
void LookTurn_EaseYaw(MotionAxis *axis, int dir, unsigned char enabled);
int LookTurn_IsDone(MotionAxis *axis);
unsigned char LookTurn_IsInRange(MotionAxis *axis);
void LookTurn_Return(MotionAxis *axis);
void LookTurn_StepYaw(MotionAxis *axis, int dir, unsigned char inRange, unsigned char returnAtLimit);
#ifdef __cplusplus
void LookTurn_StepPitch(MotionAxis *axis, int dir, bool inRange, bool returnAtLimit);
}
#endif

#endif
