#include "game/bg_field.h"
#include "game/dungeon_map.h"
#include "game/save.h"
#include "game/vec.h"
#include "game/game_camera.h"
#include "game/field_model.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/bg_field_funcs.h"
#include "game/design_data_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/model_funcs.h"

extern "C" {
extern struct GameCamera *g_Camera;

void BgField_Update(BgField *bgField)
{
    if (((struct DungeonMap *)bgField->map)) {
        struct Vec3WA pos;
        void *act = Actor_FindByKind(g_Camera->actorKind);
        int n, i;
        if (act) {
            Actor_GetPos((Actor *)act, &pos);
        } else {
            struct Vec3WA tmp;
            struct Vec3WA *pt = &tmp;
            tmp.x = g_Camera->target.x;
            tmp.y = g_Camera->target.y;
            tmp.z = g_Camera->target.z;
            pos = tmp;
        }
        BgField_CollectParts(bgField, &pos, 4.0f);
        n = DesignData_GetModelCount((DesignData *)(((struct DungeonMap *)bgField->map)->design));
        for (i = 0; i < n; i++) {
            struct FieldModel *e = ((struct FieldModel **)((struct DungeonMap *)bgField->map)->models)[i];
            if (e && (e->flags & 2)) {
                Model_UpdateMaterialAnim((Model *)e->models);
            }
        }
    }
    FieldObj_UpdateIfRunning();
    if (((int)bgField->flags) & 1) {
        if (g_GameState.flags & GAME_DUNGEON) {
            BgField_UpdateDungeonModels(bgField);
        } else {
            BgField_UpdateModels(bgField);
        }
    } else {
        BgField_UpdateModels(bgField);
    }
    BgField_UpdatePaletteFade(bgField);
    BgField_UpdateColorFade(bgField);
}
}
