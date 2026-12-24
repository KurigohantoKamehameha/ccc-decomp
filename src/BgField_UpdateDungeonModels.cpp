#include "game/save.h"
#include "game/bg_field.h"
#include "game/dungeon_map.h"
#include "game/field_model.h"
#include "game/bg_field_funcs.h"
#include "game/design_data_funcs.h"
#include "game/field_asset_funcs.h"
#include "game/model_funcs.h"
#include "game/palette_anim_funcs.h"

extern "C" {
typedef struct Sub {
    unsigned int flags;
    char p4[0x144 - 4];
    unsigned char alpha;
} Sub;

typedef struct E {
    unsigned int flags;
    char p4[0xC];
    Sub sub;
    char p[0x6A0 - 0x10 - sizeof(Sub)];
    int active;
    int max;
    int cnt;
    float a;
    float b;
    char p6B4[0x6C0 - 0x6B4];
} E;

void BgField_UpdateDungeonModels(BgField *bgField)
{
    int i;
    if (g_GameState.pauseMode)
        return;
    FieldAsset_UpdatePropColors();
    if (((DungeonMap *)bgField->map)) {
        int n = DesignData_GetModelCount((DesignData *)(int)(((DungeonMap *)bgField->map)->design));
        FieldModel **list = (FieldModel **)(((DungeonMap *)bgField->map)->models);
        int j;
        for (j = 0; j < n; j++) {
            FieldModel *z = list[j];
            if (z && ((unsigned int *)z->models) && (*((unsigned int *)z->models) & 0x1000))
                PaletteAnim_Update((PaletteAnim *)z->paletteAnim);
        }
    }
    for (i = 0; i < 5; i++) {
        if (!(((E *)((unsigned int *)bgField->models))[i].flags & 1) || (((E *)((unsigned int *)bgField->models))[i].flags & 0x20))
            continue;
        if (((E *)((unsigned int *)bgField->models))[i].active) {
            float v;
            ((E *)((unsigned int *)bgField->models))[i].cnt++;
            if (((E *)((unsigned int *)bgField->models))[i].cnt < ((E *)((unsigned int *)bgField->models))[i].max)
                v = ((E *)((unsigned int *)bgField->models))[i].a +
                    (((E *)((unsigned int *)bgField->models))[i].b - ((E *)((unsigned int *)bgField->models))[i].a) /
                        ((E *)((unsigned int *)bgField->models))[i].max * ((E *)((unsigned int *)bgField->models))[i].cnt;
            else
                v = ((E *)((unsigned int *)bgField->models))[i].b;
            {
                Sub *sub = &((E *)((unsigned int *)bgField->models))[i].sub;
                sub->flags |= 0x40;
                sub->alpha = v * 255.0f;
            }
        }
        Model_Update((Model *)(&((E *)((unsigned int *)bgField->models))[i].sub));
    }
    if (!g_GameState.pauseMode)
        bgField->dungeonAnimTime += bgField->dungeonAnimStep;
}
}
