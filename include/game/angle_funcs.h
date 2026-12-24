#ifndef GAME_ANGLE_FUNCS_H
#define GAME_ANGLE_FUNCS_H

typedef struct Vec3 Vec3;

#ifdef __cplusplus
extern "C" {
#endif
float Angle_AbsDiff(float a, float b);
float Angle_AbsDiffRad(float arg0, float arg1);
float Angle_Diff(float a0, float a1);
float Angle_FromXZ(float a, float b, float c);
float Angle_GetLength(float x, float y, float z);
float Angle_GetPitch(float x, float y, float z);
void Angle_InitGlobal(void);
void Angle_InitGlobalAxis(void);
unsigned char Angle_IsFar(float a, float b, float tol);
unsigned char Angle_IsNear(void *a, float x, float y, float t);
void Angle_RotateY(Vec3 *out, Vec3 *in);
float Angle_ToDeg(float x);
float Angle_ToRad(float x);
float Angle_Wrap360(float a0);
#ifdef __cplusplus
}
#endif

#endif
