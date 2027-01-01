#include "game/addr.h"
#include "game/glyph_map.h"
#include "game/file_funcs.h"
#include "game/glyph_map_funcs.h"
#include "game/mem_funcs.h"
#include "game/vfpu_funcs.h"

GlyphMap *GlyphMap_Ctor(GlyphMap *glyphMap)
{
    glyphMap->cellHeight = 0;
    return glyphMap;
}

void GlyphMap_Dtor(GlyphMap *glyphMap, int flag)
{
    if (glyphMap) {
        GlyphMap_Unload(glyphMap);
        if (flag & 1)
            Mem_Free(glyphMap);
    }
}

void GlyphMap_Unload(GlyphMap *glyphMap)
{
    if (glyphMap->cellHeight) {
        File_Free((void *)AS_POINTER(glyphMap->cellHeight));
        glyphMap->cellHeight = 0;
    }
}

void *GlyphMap_GetTable(GlyphMap *glyphMap)
{
    return ((void *)AS_POINTER(glyphMap->cellHeight));
}

struct E {
    short id;
    short a, b;
};

struct T {
    int n;
    E e[1];
};

int GlyphMap_FindIndex(Font *font, short id)
{
    T *table = (T *)GlyphMap_GetTable((GlyphMap *)font);
    if (table) {
        int count = table->n;
        E *entries = table->e;
        int i;
        for (i = 0; i < count; i++) {
            if (entries[i].id == id)
                return i;
        }
    }
    return -1;
}

typedef struct Ent {
    short id;
    signed char s[4];
} Ent;

typedef struct Tbl {
    int n;
    Ent e[1];
} Tbl;

void GlyphMap_GetUtf8(Addr glyphMap, short id, char *out, int *lengthOut)
{
    Tbl *table = (Tbl *)GlyphMap_GetTable((GlyphMap *)glyphMap);
    int length = 0;
    if (table) {
        Ent *entry = table->e;
        short i;
        for (i = 0; i < table->n; i++) {
            if (entry[i].id == id) {
                signed char lead = entry[i].s[0];
                if (((lead & 0xF0) ^ 0xF0) == 0)
                    length = 4;
                else if (((lead & 0xE0) ^ 0xE0) == 0)
                    length = 3;
                else if (((lead & 0xC0) ^ 0xC0) == 0)
                    length = 2;
                else if ((unsigned char)lead < 0x80)
                    length = 1;
                if (length > 0 && out)
                    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)entry[i].s, length);
                break;
            }
        }
    }
    if (lengthOut)
        *lengthOut = length;
}
