#ifndef GAME_COLOR_ANIM_FUNCS_H
#define GAME_COLOR_ANIM_FUNCS_H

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
Rgba ColorAnim_GetColor(void *m, Vec4View *t);
float ColorAnim_GetLength(ColorAnim *colorAnim);
void ColorAnim_Init(ColorKeyAnim *colorKeyAnim, void *t);
void ColorAnim_Load(ColorAnim *colorAnim, char *src);
void ColorAnim_LoadMode4(ColorAnim *colorAnim, char *src);
void ColorAnim_Relocate(ColorAnim *colorAnim);
void ColorAnim_Unload(ColorAnim *colorAnim);
void ColorAnim_Update(void *s, int frame);
void ColorAnim_WriteColor(ColorAnim *colorAnim, int a1, unsigned int *dst, float time);
#ifdef __cplusplus
}
#endif

#endif
