#ifndef GAME_TEXT_FUNCS_H
#define GAME_TEXT_FUNCS_H

#include "game/addr.h"
#include "game/bool.h"

typedef struct Font Font;
typedef struct GfxTextCmd GfxTextCmd;
typedef struct Vec2 Vec2;

#ifdef __cplusplus
extern "C" {
#endif
void Text_CopyBytes(char *dst, const char *src, int count);
int Text_Draw(float x, float y, float sx, float sy, int charWidth, int charHeight, const char *str, int align, unsigned int color, int blend, unsigned int image, int layer, int priority, Addr s4, Addr s3);
int Text_DrawFontGlyphs(GfxTextCmd *gfxTextCmd, Font *font, int perRow, int unused, int perPage, const char *str, const char *end, int baseCount, float x, float y, int first, int width);
int Text_DrawFormatted(float x, float y, float sx, float sy, int charWidth, int charHeight, int fadeSpan, int charDelay, int time, int wrap, const char *str, int align, int color, int blend, unsigned int image, int layer, int priority, Addr s4, Addr s3);
void Text_DrawFormattedVec(const Vec2 *origin, const Vec2 *scale, const Vec2 *clip, const char *format, int align, int color, int font, int style, int limit);
int Text_DrawGlyphs(GfxTextCmd *cmd);
int Text_DrawTwoColor(float x, float y, float sx, float sy, int charWidth, int charHeight, const char *str, int align, unsigned int topColor, unsigned int bottomColor, int blend, unsigned int image, int layer, int priority, Addr s5, Addr s4);
void Text_DrawVec(const Vec2 *origin, const Vec2 *scale, const Vec2 *clip, const char *text, unsigned int color, int font, int style, int align);
char *Text_Expand(const char *src, char *out, int size);
int Text_GetNumberVar(int i);
bool Text_HasRuby(char *text);
int Text_Measure(const char *str, int maxChars, int maxLine);
int Text_MeasureExpanded(unsigned char *text, int maxLine);
int Text_Parse(const char *src, int charWidth, int charHeight, int wrap, int maxLine, int *width, int *lines, int charDelay, int *time, int *length, int space);
void Text_SetNumberVar(int index, int value);
#ifdef __cplusplus
}
#endif

#endif
