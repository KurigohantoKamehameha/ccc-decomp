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
        File_Free((void *)glyphMap->cellHeight);
        glyphMap->cellHeight = 0;
    }
}

void *GlyphMap_GetTable(GlyphMap *glyphMap)
{
    return ((void *)glyphMap->cellHeight);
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
        int n = table->n;
        E *e = table->e;
        int i;
        for (i = 0; i < n; i++) {
            if (e[i].id == id)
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

void GlyphMap_GetUtf8(int a, short id, char *out, int *len)
{
    Tbl *table = (Tbl *)GlyphMap_GetTable((GlyphMap *)a);
    int n = 0;
    if (table) {
        Ent *entry = table->e;
        short i;
        for (i = 0; i < table->n; i++) {
            if (entry[i].id == id) {
                signed char c = entry[i].s[0];
                if (((c & 0xF0) ^ 0xF0) == 0)
                    n = 4;
                else if (((c & 0xE0) ^ 0xE0) == 0)
                    n = 3;
                else if (((c & 0xC0) ^ 0xC0) == 0)
                    n = 2;
                else if ((unsigned char)c < 0x80)
                    n = 1;
                if (n > 0 && out)
                    sceVfpuMemcpy((unsigned int *)out, (const unsigned int *)entry[i].s, n);
                break;
            }
        }
    }
    if (len)
        *len = n;
}
