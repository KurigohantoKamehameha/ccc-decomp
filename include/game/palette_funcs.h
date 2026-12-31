#ifndef GAME_PALETTE_FUNCS_H
#define GAME_PALETTE_FUNCS_H

#include "game/addr.h"

typedef struct Palette Palette;

#ifdef __cplusplus
extern "C" {
#endif
void Palette_ClearKeyColor(Palette *t, unsigned char r, unsigned char g, unsigned char b);
void Palette_ColorToGray(Addr kind, Addr format, void *colors, int index);
void Palette_ColorToSepia(int kind, Addr format, void *colors, int index);
int Palette_Copy16x16(Palette *palette, void *dst);
unsigned char Palette_Copy16x32(Palette *palette, Addr dst);
int Palette_Copy256x16(Palette *palette, void *dst);
int Palette_Copy256x32(Palette *palette, void *dst);
int Palette_CopyIf16x32(void *dst, Palette *palette);
int Palette_GetColorCount(Addr kind);
int Palette_GetFormat(Palette *palette);
int Palette_GetKind(Palette *palette);
void Palette_Rotate(Palette *p, unsigned char row, unsigned char start, unsigned char count, unsigned char back);
void Palette_SetColor(int psm, int fmt, void *colors, int index, int r, int g, int b, int a);
void Palette_ToGray(void *kind, void *format, Addr colors);
void Palette_ToSepia(int kind, Addr format, Addr colors);
#ifdef __cplusplus
}
#endif

#endif
