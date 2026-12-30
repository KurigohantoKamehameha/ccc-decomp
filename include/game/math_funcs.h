#ifndef GAME_MATH_FUNCS_H
#define GAME_MATH_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
float Math_CatmullRom(float before, float from, float to, float after, float t);
float Math_DegToRad(float degrees);
void Math_Lerp(float *out, float from, float to, float t);
#ifdef __cplusplus
}
#endif

#endif
