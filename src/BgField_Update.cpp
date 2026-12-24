#include "game/bg_field.h"
#include "game/dungeon_map.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/vec.h"
#include "game/game_camera.h"
#include "game/field_model.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"

extern "C" {
extern struct GameCamera *g_Camera;
void BgField_CollectParts(struct BgField *, struct Vec3WA *, float);
int DesignData_GetModelCount(void *);
void Model_UpdateMaterialAnim(void *);
void FieldObj_UpdateIfRunning(void);
void BgField_UpdateDungeonModels(struct BgField *);
void BgField_UpdateModels(struct BgField *);
void BgField_UpdatePaletteFade(struct BgField *);
void BgField_UpdateColorFade(struct BgField *);

void BgField_Update(struct BgField *s)
{
    if (((struct DungeonMap *)s->map)) {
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
        BgField_CollectParts(s, &pos, 4.0f);
        n = DesignData_GetModelCount(((struct DungeonMap *)s->map)->design);
        for (i = 0; i < n; i++) {
            struct FieldModel *e = ((struct FieldModel **)((struct DungeonMap *)s->map)->models)[i];
            if (e && (e->flags & 2)) {
                Model_UpdateMaterialAnim(e->models);
            }
        }
    }
    FieldObj_UpdateIfRunning();
    if (((int)s->flags) & 1) {
        if (g_GameState.flags & GAME_DUNGEON) {
            BgField_UpdateDungeonModels(s);
        } else {
            BgField_UpdateModels(s);
        }
    } else {
        BgField_UpdateModels(s);
    }
    BgField_UpdatePaletteFade(s);
    BgField_UpdateColorFade(s);
}
}
