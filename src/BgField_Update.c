#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/vec.h"

struct GlobalA {
    char pad0[0x330];
    float f330;
    float f334;
    float f338;
    char pad1[0x3BC - 0x33C];
    int f3BC;
};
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

extern struct GlobalA *D_08A27468;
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
        void *act = Actor_FindByKind(D_08A27468->f3BC);
        int n, i;
        if (act) {
            Actor_GetPos(act, &pos);
        } else {
            struct Vec3WA tmp;
            struct Vec3WA *pt = &tmp;
            tmp.x = D_08A27468->f330;
            tmp.y = D_08A27468->f334;
            tmp.z = D_08A27468->f338;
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
