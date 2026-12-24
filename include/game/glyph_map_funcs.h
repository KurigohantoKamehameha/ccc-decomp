#ifndef GAME_GLYPH_MAP_FUNCS_H
#define GAME_GLYPH_MAP_FUNCS_H

struct Font;
struct GlyphMap;

extern "C" {
GlyphMap *GlyphMap_Ctor(GlyphMap *glyphMap);
void GlyphMap_Dtor(GlyphMap *glyphMap, int flag);
int GlyphMap_FindIndex(Font *a, short id);
void *GlyphMap_GetTable(GlyphMap *glyphMap);
void GlyphMap_GetUtf8(int a, short id, char *out, int *len);
void GlyphMap_Unload(GlyphMap *glyphMap);
}

#endif
