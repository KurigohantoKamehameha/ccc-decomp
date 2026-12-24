#ifndef GAME_MATH_FUNCS_H
#define GAME_MATH_FUNCS_H

extern "C" {
float Math_CatmullRom(float a, float b, float c, float d, float t);
float Math_DegToRad(float x0);
void Math_Lerp(float *out, float a, float b, float t);
}

#endif
