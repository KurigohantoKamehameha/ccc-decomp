#ifndef GAME_PALETTE_FUNCS_H
#define GAME_PALETTE_FUNCS_H

typedef struct Palette Palette;

#ifdef __cplusplus
extern "C" {
#endif
void Palette_ClearKeyColor(Palette *t, unsigned char r, unsigned char g, unsigned char b);
void Palette_ColorToGray(int a0, int a1, void *a2, int a3);
void Palette_ColorToSepia(int a0, int a1, void *a2, int a3);
int Palette_Copy16x16(Palette *h, void *dst);
unsigned char Palette_Copy16x32(Palette *p0, int p1);
int Palette_Copy256x16(Palette *h, void *dst);
int Palette_Copy256x32(Palette *h, void *dst);
int Palette_CopyIf16x32(void *x, Palette *h);
int Palette_GetColorCount(int t);
int Palette_GetFormat(Palette *h);
int Palette_GetKind(Palette *h);
void Palette_Rotate(Palette *p, unsigned char row, unsigned char start, unsigned char count, unsigned char back);
void Palette_SetColor(int psm, int fmt, void *p, int i, int r, int g, int b, int a);
void Palette_ToGray(void *a, void *b, int c);
void Palette_ToSepia(int arg0, int arg1, int arg2);
#ifdef __cplusplus
}
#endif

#endif
