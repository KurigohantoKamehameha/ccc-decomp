#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/vec.h"
#include "game/game_camera.h"
struct Ent {
    void *f0;
    char pad[0x498 - 4];
    int f498;
};
struct SubC {
    struct Ent **f0;
    int f4;
    void *f8;
};
struct Obj {
    int f0;
    int f4;
    int f8;
    struct SubC *fC;
};

extern struct GameCamera *g_Camera;
void *Actor_FindByKind(int);
void BgField_CollectParts(struct Obj *, struct Vec3WA *, float);
int DesignData_GetModelCount(void *);
void Model_UpdateMaterialAnim(void *);
void FieldObj_UpdateIfRunning(void);
void BgField_UpdateDungeonModels(struct Obj *);
void BgField_UpdateModels(struct Obj *);
void BgField_UpdatePaletteFade(struct Obj *);
void BgField_UpdateColorFade(struct Obj *);
void BgField_Update(struct Obj *s) {
    if (s->fC) {
        struct Vec3WA pos;
        void *act = Actor_FindByKind(g_Camera->actorKind);
        int n, i;
        if (act) {
            Actor_GetPos(act, &pos);
        } else {
            struct Vec3WA tmp;
            struct Vec3WA *pt = &tmp;
            tmp.x = g_Camera->target.x;
            tmp.y = g_Camera->target.y;
            tmp.z = g_Camera->target.z;
            pos = tmp;
        }
        BgField_CollectParts(s, &pos, 4.0f);
        n = DesignData_GetModelCount(s->fC->f8);
        for (i = 0; i < n; i++) {
            struct Ent *e = s->fC->f0[i];
            if (e && (e->f498 & 2)) {
                Model_UpdateMaterialAnim(e->f0);
            }
        }
    }
    FieldObj_UpdateIfRunning();
    if (s->f4 & 1) {
        if (g_GameState.flags & 0x40) {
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
