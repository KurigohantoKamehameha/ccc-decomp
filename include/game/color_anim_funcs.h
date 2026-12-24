#ifndef GAME_COLOR_ANIM_FUNCS_H
#define GAME_COLOR_ANIM_FUNCS_H

struct ColorAnim;
struct ColorKeyAnim;
struct Track;

extern "C" {
ColorAnim *ColorAnim_Ctor(ColorAnim *colorAnim);
void ColorAnim_Dtor(ColorAnim *colorAnim, int flag);
Track *ColorAnim_FindKeys(ColorAnim *colorAnim, int id, void *prev, void *next, float t);
float ColorAnim_GetLength(ColorAnim *colorAnim);
void ColorAnim_Init(ColorKeyAnim *colorKeyAnim, void *t);
void ColorAnim_Load(ColorAnim *colorAnim, char *src);
void ColorAnim_LoadMode4(ColorAnim *colorAnim, char *src);
void ColorAnim_Relocate(ColorAnim *colorAnim);
void ColorAnim_Unload(ColorAnim *colorAnim);
void ColorAnim_Update(void *s, int frame);
void ColorAnim_WriteColor(ColorAnim *colorAnim, int a1, unsigned int *dst, float time);
}

#endif
