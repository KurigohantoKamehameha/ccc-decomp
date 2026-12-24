#include "game/script_context.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/script.h"
#include "game/vec.h"
#include "game/field_obj.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"

extern "C" {
struct Sub168 {
    char pad[0x40];
    struct Mat44A mat;
};

extern struct ScriptContext g_ScriptContext;

int FieldObj_Update(struct FieldObj *s)
{
    int res;
    if ((s->flags & 0x10) && !(g_GameState.flags & GAME_FIELD_ACTIVE)) {
        return 1;
    }
    g_ScriptContext.object = s;
    g_ScriptContext.actor = (Actor *)s->actor;
    res = Script_Update((Script *)s, 0);
    if (s->attachActorId >= 0) {
        Actor *p = Actor_FindById(s->attachActorId);
        if (p) {
            struct Mat44A mat;
            if (Actor_GetBoneMatrix(p, s->attachBone, &mat)) {
                struct Sub168 *sub = (Sub168 *)s->model;
                if (sub) {
                    struct Vec4A sc;
                    struct Mat44A m2;
                    struct Vec4A *psc = &sc;
                    sc.x = 10.0f;
                    sc.y = 10.0f;
                    sc.z = 10.0f;
                    sc.w = 10.0f;
                    Vfpu_Mat4Identity(&m2);
                    m2.m[0][0] = sc.x;
                    m2.m[1][1] = sc.y;
                    m2.m[2][2] = sc.z;
                    Vfpu_Mat4Mul(&mat, &mat, &m2);
                    sub->mat = mat;
                }
            }
        }
    }
    return res;
}
}
