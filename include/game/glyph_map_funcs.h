#ifndef GAME_GLYPH_MAP_FUNCS_H
#define GAME_GLYPH_MAP_FUNCS_H

#include "game/addr.h"

typedef struct Font Font;
typedef struct GlyphMap GlyphMap;

#ifdef __cplusplus
extern "C" {
#endif
GlyphMap *GlyphMap_Ctor(GlyphMap *glyphMap);
void GlyphMap_Dtor(GlyphMap *glyphMap, int flag);
int GlyphMap_FindIndex(Font *a, short id);
void *GlyphMap_GetTable(GlyphMap *glyphMap);
void GlyphMap_GetUtf8(Addr glyphMap, short id, char *out, int *lengthOut);
void GlyphMap_Unload(GlyphMap *glyphMap);
#ifdef __cplusplus
}
#endif

#endif
