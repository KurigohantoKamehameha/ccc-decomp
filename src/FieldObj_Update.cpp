#include "game/script_context.h"
#include "game/save.h"
#include "game/script.h"
#include "game/vec.h"
#include "game/field_obj.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/field_obj_funcs.h"
#include "game/script_funcs.h"
#include "game/vfpu_funcs.h"

extern "C" {
struct Sub168 {
    char pad[0x40];
    struct Mat44A mat;
};

extern struct ScriptContext g_ScriptContext;

int FieldObj_Update(FieldObj *fieldObj)
{
    int res;
    if ((fieldObj->flags & 0x10) && !(g_GameState.flags & GAME_FIELD_ACTIVE)) {
        return 1;
    }
    g_ScriptContext.object = fieldObj;
    g_ScriptContext.actor = (Actor *)fieldObj->actor;
    res = Script_Update((Script *)fieldObj, 0);
    if (fieldObj->attachActorId >= 0) {
        Actor *p = Actor_FindById(fieldObj->attachActorId);
        if (p) {
            struct Mat44A mat;
            if (Actor_GetBoneMatrix(p, fieldObj->attachBone, &mat)) {
                struct Sub168 *sub = (Sub168 *)fieldObj->model;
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
