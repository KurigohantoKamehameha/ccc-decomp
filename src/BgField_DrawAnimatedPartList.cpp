#include "game/save.h"
#include "game/vec.h"
#include "game/bg_field.h"
#include "game/game_flags.h"
#include "game/bg_field_funcs.h"
#include "game/model_funcs.h"

extern "C" {
typedef struct Res {
    int *data;
} Res;

typedef struct Mdl {
    unsigned int flags;
    int loaded;
    char pad[0x10 - 8];
    Vec3 pos;
    char pad1C[8];
    float scale;
} Mdl;

typedef struct Ent {
    Res *res;
    char pad4[8];
    float alpha;
    float size;
    char pad14[0xC];
    Vec3 pos;
    char pad2C[4];
    Mdl mdl;
    char pad58[0x174 - 0x58];
    unsigned char alpha8;
    char pad175[0x260 - 0x175];
} Ent;

void BgField_DrawAnimatedPartList(BgField *bgField, int arg1, float arg2)
{
    Ent *e;
    Ent *end;
    if (!(g_GameState.flags & GAME_DUNGEON))
        return;
    if (bgField->flags & 2)
        return;
    if (!bgField->map)
        return;
    e = (Ent *)BgField_AnimPartsBegin(bgField);
    end = (Ent *)BgField_AnimPartsEnd(bgField);
    for (; e != end; e++) {
        if (e) {
            Res *r = e->res;
            if (r) {
                Mdl *d = &e->mdl;
                Vec3 *p = &e->pos;
                if (!e->mdl.loaded) {
                    Model_InitFrom((Model *)d, (Model *)r->data, *r->data, 0);
                    Model_CopyAnims((Model *)d, (Model *)r->data);
                }
                if (p) {
                    e->mdl.pos.x = p->x;
                    e->mdl.pos.y = p->y;
                    e->mdl.pos.z = p->z;
                }
                e->mdl.scale = e->size;
                Model_SetScale((Model *)d, 0.1f);
                e->alpha8 = (int)(e->alpha * 255.0f);
                e->mdl.flags |= 0x40;
                Model_BuildYawMatrix(d, e->size);
                Model_DrawLists((Model *)d);
            }
        }
    }
}
}
