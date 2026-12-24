#include "game/field_map.h"
#include "game/bg_field_funcs.h"
#include "game/field_map_funcs.h"
#include "game/model_funcs.h"
#include "game/render_task_funcs.h"
#include "game/screen_fx_funcs.h"

extern "C" {
typedef struct Entry
{
    unsigned int flags;
    char pad[0xC];
    char data[0x6B0];
} Entry;

void FieldMap_Draw(FieldMap *map)
{
    if (map->script) {
        int i, offset;
        RenderTask_UpdateAll((MobLayout *)map->script);
        if (!map->hideEffects)
            BgField_ApplyCurrentFog();
        i = 0;
        offset = 0;
        do {
            Entry *entry = (Entry *)((char *)map->models + offset);
            if (entry->flags & 1)
                Model_Draw((Model *)entry->data);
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
