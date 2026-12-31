#ifndef GAME_COLOR_ANIM_FUNCS_H
#define GAME_COLOR_ANIM_FUNCS_H

#include "game/addr.h"

typedef struct ColorAnim ColorAnim;
typedef struct ColorKeyAnim ColorKeyAnim;
typedef struct Rgba Rgba;
typedef struct Vec4View Vec4View;

#ifdef __cplusplus
extern "C" {
#endif
ColorAnim *ColorAnim_Ctor(ColorAnim *colorAnim);
void ColorAnim_Dtor(ColorAnim *colorAnim, int flag);
void *ColorAnim_FindKeys(ColorAnim *colorAnim, int id, void *prev, void *next, float t);
Rgba ColorAnim_GetColor(void *animPtr, Vec4View *scale);
float ColorAnim_GetLength(ColorAnim *colorAnim);
void ColorAnim_Init(ColorKeyAnim *colorKeyAnim, void *keys);
void ColorAnim_Load(ColorAnim *colorAnim, char *src);
void ColorAnim_LoadAtHeapEnd(ColorAnim *colorAnim, char *src);
void ColorAnim_Relocate(ColorAnim *colorAnim);
void ColorAnim_Unload(ColorAnim *colorAnim);
void ColorAnim_Update(void *anim, Addr frame);
void ColorAnim_WriteColor(ColorAnim *colorAnim, int id, unsigned int *dst, float time);
#ifdef __cplusplus
}
#endif

#endif
