#ifndef GAME_LOOK_TURN_FUNCS_H
#define GAME_LOOK_TURN_FUNCS_H

typedef struct MotionAxis MotionAxis;

#ifdef __cplusplus
extern "C" {
#endif
MotionAxis *LookTurn_Ctor(MotionAxis *axis);
float LookTurn_Ease(MotionAxis *axis);
void LookTurn_EasePitch(MotionAxis *object, int mode, unsigned char enabled);
void LookTurn_EaseYaw(MotionAxis *object, int mode, unsigned char enabled);
int LookTurn_IsDone(MotionAxis *axis);
unsigned int LookTurn_IsInRange(MotionAxis *axis);
void LookTurn_Return(MotionAxis *axis);
void LookTurn_StepYaw(MotionAxis *axis, int mode, unsigned char b, unsigned char c);
#ifdef __cplusplus
void LookTurn_StepPitch(MotionAxis *axis, int dir, bool wrap, bool keep);
}
#endif

#endif
