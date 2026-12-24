#ifndef GAME_FONT_FUNCS_H
#define GAME_FONT_FUNCS_H

extern "C" {
int Font_Init(void);
void Font_InitStatic(void);
void Font_LoadGlyphMap(void *hArg, const char *name);
void Font_SetCellSize(int *p, int a, int b);
}

#endif
