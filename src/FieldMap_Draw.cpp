#include "game/field_map.h"

extern "C" {
typedef struct Entry
{
    unsigned int flags;
    char pad[0xC];
    char data[0x6B0];
} Entry;

extern void RenderTask_UpdateAll(void *);
extern void BgField_ApplyCurrentFog(void);
extern void Model_Draw(void *);
extern void ScreenFx_DrawWave(void);
extern void FieldMap_SetColor(FieldMap *, int);

void FieldMap_Draw(FieldMap *map)
{
    if (map->script) {
        int i, offset;
        RenderTask_UpdateAll(map->script);
        if (!map->hideEffects)
            BgField_ApplyCurrentFog();
        i = 0;
        offset = 0;
        do {
            Entry *entry = (Entry *)((char *)map->models + offset);
            if (entry->flags & 1)
                Model_Draw(entry->data);
            ++i;
            offset += 0x6C0;
        } while (i < 5);
        if (!map->hideEffects)
            ScreenFx_DrawWave();
        if (map->fadeLength >= 0)
            FieldMap_SetColor(map, map->color);
    }
}
}
