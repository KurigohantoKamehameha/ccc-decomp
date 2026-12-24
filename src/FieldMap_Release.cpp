#include "game/field_map.h"
#include "game/bg_field_funcs.h"
#include "game/color_anim_funcs.h"
#include "game/field_map_funcs.h"
#include "game/file_funcs.h"
#include "game/material_anim_funcs.h"
#include "game/model_funcs.h"
#include "game/motion_funcs.h"
#include "game/script_funcs.h"
#include "game/uv_anim_data_funcs.h"

extern "C" {
typedef struct E {
    int f0;
    char p4[0xC];
    char m10[0x240 - 0x10];
    char m240[0x264 - 0x240];
    char m264[8];
    char m26C[8];
    char m274[0x6C0 - 0x274];
} E;

extern void Model_Reset(void *);

void FieldMap_Release(FieldMap *map)
{
    int i;
    if (map->extraFile)
        File_Free(map->extraFile);
    if (BgField_GetId() == map->mapId) {
        for (i = 0; i < 5; i++) {
            E *e = (E *)&map->models[i];
            Model_Unload((Model *)e->m10);
            Model_Reset(e->m10);
            Model_ClearMotions((Model *)e->m10);
            e->f0 = 0;
        }
        if (map->script) {
            Script_Dtor((int)map->script, 3);
            map->script = 0;
        }
    } else {
        for (i = 0; i < 5; i++) {
            E *e = (E *)&map->models[i];
            UvAnimData_Release((UvAnimData *)e->m240);
            MaterialAnim_Release((MaterialAnim *)e->m274);
            Motion_Release((Motion *)e->m26C);
            ColorAnim_Unload((ColorAnim *)e->m264);
            Model_Unload((Model *)e->m10);
            Model_Reset(e->m10);
            Model_ClearMotions((Model *)e->m10);
            e->f0 = 0;
        }
        if (map->script) {
            Script_Dtor((int)map->script, 3);
            map->script = 0;
        }
        FieldMap_ReleasePak(map);
    }
}
}
