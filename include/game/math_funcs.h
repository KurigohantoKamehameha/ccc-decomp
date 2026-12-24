#ifndef GAME_MATH_FUNCS_H
#define GAME_MATH_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
float Math_CatmullRom(float a, float b, float c, float d, float t);
float Math_DegToRad(float x0);
void Math_Lerp(float *out, float a, float b, float t);
#ifdef __cplusplus
}
#endif

#endif
