#ifndef GAME_TEXT_FUNCS_H
#define GAME_TEXT_FUNCS_H

#include "game/bool.h"

typedef struct Font Font;
typedef struct GfxTextCmd GfxTextCmd;
typedef struct Vec2 Vec2;

#ifdef __cplusplus
extern "C" {
#endif
void Text_CopyBytes(char *d, const char *s, int n);
int Text_Draw(float x, float y, float sx, float sy, int w, int h, const char *str, int align, unsigned int color, int blend, unsigned int f1C, int a7, int s5, int s4, int s3);
int Text_DrawFontGlyphs(GfxTextCmd *gfxTextCmd, Font *font, int perRow, int unused, int perPage, const char *str, const char *end, int n, float x, float y, int first, int width);
int Text_DrawFormatted(float x, float y, int w, int h, int speed, int adv, int time, int f24, const char *str, int align, int color, float sx, float sy, int blend, unsigned int f1C, int a7, int s5, int s4, int s3);
void Text_DrawFormattedVec(const Vec2 *origin, const Vec2 *scale, const Vec2 *clip, const char *format, int align, int color, int font, int style, int limit);
int Text_DrawGlyphs(GfxTextCmd *o);
int Text_DrawTwoColor(float x, float y, float sx, float sy, int w, int h, const char *str, int align, unsigned int col1, unsigned int col2, int blend, unsigned int f1C, int s7, int s6, int s5, int s4);
void Text_DrawVec(const Vec2 *origin, const Vec2 *scale, const Vec2 *clip, const char *text, unsigned int color, int font, int style, int align);
char *Text_Expand(const char *src, char *out, int size);
int Text_GetNumberVar(int i);
bool Text_HasRuby(char *param_1);
int Text_Measure(const char *str, int a, int maxLine);
int Text_MeasureExpanded(unsigned char *text, int maxLine);
int Text_Parse(const char *src, int w, int h, int wrap, int maxLine, int *width, int *lines, int adv, int *time, int *length, int space);
void Text_SetNumberVar(int i, int v);
#ifdef __cplusplus
}
#endif

#endif
