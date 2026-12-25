#include "game/field_map.h"
#include "game/field_map_funcs.h"

extern "C" {
void FieldMap_FadeDark(unsigned int *mapArg, int duration)
{
    FieldMap *map = (FieldMap *)mapArg;
    int color;
    if (map->script != 0) {
        if (duration == 0) {
            map->fadeTime = -1;
            map->fadeLength = -1;
            FieldMap_SetColor(map, 0xff282828);
            return;
        }
        map->fadeTime = 0;
        map->fadeLength = duration;
        {
            Model *model = &map->models->model;
            map->fadeFrom = (color = model->color);
        }
        map->fadeTo = -0xd7d7d8;
        map->color = map->fadeFrom;
    }
}
}
