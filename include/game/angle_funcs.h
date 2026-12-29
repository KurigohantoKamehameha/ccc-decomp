#ifndef GAME_ANGLE_FUNCS_H
#define GAME_ANGLE_FUNCS_H

#include "game/vec.h"

// Angles are in degrees, except in AbsDiffRad and ToDeg.
#ifdef __cplusplus
extern "C" {
#endif
float Angle_AbsDiff(float a, float b);
float Angle_AbsDiffRad(float a, float b);
float Angle_Diff(float a, float b);
float Angle_FromXZ(float x, float y, float z);
float Angle_GetLength(float x, float y, float z);
float Angle_GetPitch(float x, float y, float z);
void Angle_InitGlobal(void);
void Angle_InitGlobalAxis(void);
unsigned char Angle_IsFar(float a, float b, float tolerance);
unsigned char Angle_IsNear(float a, float b, float tolerance);
Vec3 Angle_RotateY(const Vec3 *vector, float degrees);
float Angle_ToDeg(float radians);
float Angle_ToRad(float degrees);
float Angle_Wrap360(float degrees);
#ifdef __cplusplus
}
#endif

#endif
