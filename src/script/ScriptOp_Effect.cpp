#include "game/vec_copy.h"
#include "game/effect_funcs.h"
#include "game/effect_system_funcs.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/effect.h"
#include "game/actor_funcs.h"
#include "game/collision_data_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/script_funcs.h"
#include "game/script_strings.h"
#include "game/script_op_funcs.h"
#include "game/actor.h"
#include "game/field_effect_funcs.h"
#include "game/field_obj.h"
#include "game/field_obj_funcs.h"
#include "game/script_context_globals.h"
#include "game/model_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/libc_funcs.h"
#include "game/vec_ops.h"

using namespace vec_ops;

struct EffectView : Effect {
    void Set13(bool on) { flags = (flags & ~0x2000) | (on << 13); }
};

#define F(k) (((float *)script->pc)[k])

inline void Scale(void *matrix, const Vec4A *scale)
{
    Mat4A scaling;
    Vfpu_Mat4Identity(&scaling);
    scaling.m[0] = scale->x;
    scaling.m[5] = scale->y;
    scaling.m[10] = scale->z;
    Vfpu_Mat4Mul(matrix, matrix, &scaling);
}

int *ScriptOp_Effect(Script *script)
{
    int *a;
    int *b;
    int *c;
    float *fb;
    int *pc = script->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 2:
        EffectSystem_ResetEffects();
        script->pc += 1;
        break;
    case 3:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        EffectSystem_SetPaused((unsigned char)(*a != 0));
        break;
    case 4: {
        EffectView *effect;
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        effect = (EffectView *)EffectSystem_CreateWithCallback(
            *a << 24 | *b << 12 | *c, 1, (unsigned char *)FieldEffect_Add);
        if (effect) {
            Effect_ApplySpawnParams(effect);
        }
        script->res = (int)effect;
        script->res2 = (int)effect;
        break;
    }
    case 5: {
        int *p = Script_ReadOpOperand(script, pc, &a);
        int r;
        script->pc = p;
        r = (int)Effect_CreateWithRange(*a, 0, (Vec2 *)p);
        script->res = r;
        script->res2 = r;
        script->pc += 2;
        break;
    }
    case 6:
        ScreenBreak_Start(0);
        script->pc += 1;
        break;
    case 7: {
        void *actor;
        int *p;
        int len;
        script->pc = Script_ReadOpOperand(script, pc, &a);
        script->res = 0;
        script->res2 = 0;
        actor = Actor_FindByName((const char *)script->pc);
        if (actor) {
            EffectView *effect = (EffectView *)EffectSystem_CreateWithCallback(*a, 1, (unsigned char *)FieldEffect_Add);
            if (effect) {
                Effect_ApplySpawnParams(effect);
                if (*a == 0x11F4000) {
                    effect->updateCallback = (void *)FieldEffect_FollowActorAlways;
                    effect->updateArg = actor;
                } else {
                    effect->updateCallback = (void *)FieldEffect_FollowActor;
                    effect->updateArg = actor;
                }
            }
            script->res = (int)effect;
            script->res2 = (int)effect;
        }
        SkipString(script);
        break;
    }
    case 8: {
        void *actor;
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->res = 0;
        script->res2 = 0;
        actor = 0;
        if (*b) {
            if (g_ScriptContext.actor)
                actor = g_ScriptContext.actor->partner;
        } else
            actor = g_ScriptContext.actor;
        if (actor) {
            EffectView *effect = (EffectView *)EffectSystem_CreateWithCallback(*a, 1, (unsigned char *)FieldEffect_Add);
            if (effect) {
                Effect_ApplySpawnParams(effect);
                if (*a == 0x11F4000) {
                    effect->updateCallback = (void *)FieldEffect_FollowActorAlways;
                    effect->updateArg = actor;
                } else {
                    effect->updateCallback = (void *)FieldEffect_FollowActor;
                    effect->updateArg = actor;
                }
            }
            script->res = (int)effect;
            script->res2 = (int)effect;
        }
        break;
    }
    case 9: {
        int *p = Script_ReadOpOperand(script, pc, &a);
        int r;
        script->pc = p;
        r = (int)Effect_CreateWithRange(*a, 1, (Vec2 *)p);
        script->res = r;
        script->res2 = r;
        script->pc += 2;
        break;
    }
    case 10:
        ScreenBreak_FadeOut();
        script->pc += 1;
        break;
    case 11:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        script->res = 0;
        script->res2 = 0;
        if (g_ScriptContext.object) {
            EffectView *effect = (EffectView *)EffectSystem_CreateWithCallback(*a, 1, (unsigned char *)FieldEffect_Add);
            if (effect) {
                FieldObj *fieldObj;
                Effect_ApplySpawnParams(effect);
                fieldObj = g_ScriptContext.object;
                effect->updateCallback = (void *)FieldEffect_FollowObj;
                effect->updateArg = fieldObj;
            }
            script->res = (int)effect;
            script->res2 = (int)effect;
        }
        break;
    case 12:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        if ((void *)*a)
            Effect_Delete((Effect *)((void *)*a));
        break;
    case 13: {
        EffectView *effect;
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        effect = (EffectView *)EffectSystem_CreateWithCallback(*a, 1, (unsigned char *)FieldEffect_Add);
        if (effect) {
            Effect_ApplySpawnParams(effect);
            int *x = b;
            effect->updateCallback = (void *)FieldEffect_UpdateTimeScale;
            effect->updateArg = x;
        }
        script->res = (int)effect;
        script->res2 = (int)effect;
        break;
    }
    case 14:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        script->res = 0;
        script->res2 = 0;
        if (g_ScriptContext.actor) {
            EffectView *effect = (EffectView *)EffectSystem_CreateWithCallback(*a, 1, (unsigned char *)FieldEffect_Add);
            if (effect) {
                Effect_ApplySpawnParams(effect);
            }
            script->res = (int)effect;
            script->res2 = (int)effect;
        }
        break;
    case 15:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        if (g_ScriptContext.effectFlags & 0x10) {
            FieldEffect_DeleteByKey2(*a);
            g_ScriptContext.effectFlags &= ~0x10;
        } else {
            FieldEffect_DeleteById(*a);
        }
        break;
    case 16:
        script->pc = Script_ReadOpOperands2(script, pc, &a, (int **)&fb);
        if (g_ScriptContext.effectFlags & 0x10) {
            FieldEffect_SetScaleByKey2(*a, *fb);
            g_ScriptContext.effectFlags &= ~0x10;
        } else {
            FieldEffect_SetScaleById(*a, *fb);
        }
        break;
    case 17:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        FieldEffect_SpawnWithAlpha(*a);
        break;
    case 18: {
        int x = script->pc[1];
        int y = script->pc[2];
        int zero = script->pc[3];
        script->res = 0;
        script->res2 = 0;
        if (g_ScriptContext.actor) {
            EffectView *effect = (EffectView *)FieldEffect_Attach(g_ScriptContext.actor, x, y, zero, -1.0f);
            if (effect) {
                Effect_ApplySpawnParams(effect);
            }
            script->res = (int)effect;
            script->res2 = (int)effect;
        }
        script->pc += 4;
        break;
    }
    case 100:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        g_ScriptContext.effectFlags &= ~3;
        switch (*a) {
        case 0:
            g_ScriptContext.effectPosition.x = F(0);
            g_ScriptContext.effectPosition.y = F(1);
            g_ScriptContext.effectPosition.z = F(2);
            g_ScriptContext.effectFlags |= 1;
            break;
        case 1:
            if (g_ScriptContext.actor) {
                Vec3WA q;
                Actor_GetPos(g_ScriptContext.actor, &q);
                g_ScriptContext.effectPosition.x = q.x + F(0);
                g_ScriptContext.effectPosition.y = q.y + F(1);
                g_ScriptContext.effectPosition.z = q.z + F(2);
            } else {
                Vec3WA zero;
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                g_ScriptContext.effectPosition = zero;
            }
            g_ScriptContext.effectFlags |= 1;
            break;
        case 2:
            if (g_ScriptContext.object) {
                g_ScriptContext.effectPosition.x = g_ScriptContext.object->position.x + F(0);
                g_ScriptContext.effectPosition.y = g_ScriptContext.object->position.y + F(1);
                g_ScriptContext.effectPosition.z = g_ScriptContext.object->position.z + F(2);
            } else {
                Vec3WA zero;
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                g_ScriptContext.effectPosition = zero;
            }
            g_ScriptContext.effectFlags |= 1;
            break;
        case 3:
            if (g_ScriptContext.actor) {
                MatrixRows m;
                Model_GetWorldMatrixById(&g_ScriptContext.actor->model, *b, &m);
                g_ScriptContext.effectPosition.x = m.position.x;
                g_ScriptContext.effectPosition.y = m.position.y;
                g_ScriptContext.effectPosition.z = m.position.z;
            } else {
                Vec3WA zero;
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                g_ScriptContext.effectPosition = zero;
            }
            g_ScriptContext.effectFlags |= 1;
            break;
        case 4:
            if (g_ScriptContext.object) {
                Vec3WA top;
                Vec3WA bot;
                Vec3WA out;
                g_ScriptContext.effectPosition.x = g_ScriptContext.object->position.x + F(0);
                g_ScriptContext.effectPosition.y = g_ScriptContext.object->position.y + F(1);
                g_ScriptContext.effectPosition.z = g_ScriptContext.object->position.z + F(2);
                top.x = g_ScriptContext.effectPosition.x;
                top.y = g_ScriptContext.effectPosition.y + 100.0f;
                top.z = g_ScriptContext.effectPosition.z;
                bot.x = g_ScriptContext.effectPosition.x;
                bot.y = g_ScriptContext.effectPosition.y - 100.0f;
                bot.z = g_ScriptContext.effectPosition.z;
                int hit = (int)CollisionData_RayCast(
                    (CollisionMesh *)BgField_GetCollision(), &top, &bot, 1, 1, (Vec4A *)&out, 0, 0, 0);
                if (hit)
                    g_ScriptContext.effectPosition.y = out.y;
            } else {
                Vec3WA zero;
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                g_ScriptContext.effectPosition = zero;
            }
            g_ScriptContext.effectFlags |= 1;
            break;
        case 5:
            if (g_ScriptContext.actor) {
                Vec4A t;
                Vec4A scale;
                Vec4A *psc = &scale;
                Model_GetWorldMatrixById(&g_ScriptContext.actor->model, *b, &g_ScriptContext.effectMatrix);
                t = g_ScriptContext.effectMatrix.position;
                scale.x = 100.0f;
                scale.y = 100.0f;
                scale.z = 100.0f;
                scale.w = 100.0f;
                Scale(&g_ScriptContext.effectMatrix, &scale);
                g_ScriptContext.effectMatrix.position = t;
            } else {
                Vfpu_Mat4Identity(&g_ScriptContext.effectMatrix);
            }
            g_ScriptContext.effectFlags |= 2;
            break;
        case 6:
            if (g_ScriptContext.actor->partner) {
                Vec3WA q;
                Actor_GetPos(g_ScriptContext.actor->partner, &q);
                g_ScriptContext.effectPosition.x = q.x + F(0);
                g_ScriptContext.effectPosition.y = q.y + F(1);
                g_ScriptContext.effectPosition.z = q.z + F(2);
            } else {
                g_ScriptContext.effectPosition.x = 0.0f;
                g_ScriptContext.effectPosition.y = 0.0f;
                g_ScriptContext.effectPosition.z = 0.0f;
            }
            g_ScriptContext.effectFlags |= 1;
            break;
        case 7:
            if (g_ScriptContext.actor->partner) {
                MatrixRows m;
                Model_GetWorldMatrixById(&g_ScriptContext.actor->partner->model, *b, &m);
                g_ScriptContext.effectPosition.x = m.position.x;
                g_ScriptContext.effectPosition.y = m.position.y;
                g_ScriptContext.effectPosition.z = m.position.z;
            } else {
                Vec3WA zero;
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                g_ScriptContext.effectPosition = zero;
            }
            g_ScriptContext.effectFlags |= 1;
            break;
        case 8:
            Vfpu_Mat4Identity(&g_ScriptContext.effectMatrix);
            g_ScriptContext.effectPosition.x = F(0);
            g_ScriptContext.effectPosition.y = F(1);
            g_ScriptContext.effectPosition.z = F(2);
            g_ScriptContext.effectFlags |= 2;
            break;
        case 9:
            if (g_ScriptContext.actor) {
                MatrixRows m;
                Model_GetWorldMatrixById(&g_ScriptContext.actor->model, *b, &m);
                g_ScriptContext.effectPosition.x = m.position.x - g_ScriptContext.actor->position.x;
                g_ScriptContext.effectPosition.y = m.position.y - g_ScriptContext.actor->position.y;
                g_ScriptContext.effectPosition.z = m.position.z - g_ScriptContext.actor->position.z;
                memcpy(&g_ScriptContext.effectMatrix, &g_ScriptContext.actor->right, 0x40);
            } else {
                Vfpu_Mat4Identity(&g_ScriptContext.effectMatrix);
                g_ScriptContext.effectMatrix.position.x = 0.0f;
                g_ScriptContext.effectPosition.x = 0.0f;
                g_ScriptContext.effectMatrix.position.y = 0.0f;
                g_ScriptContext.effectPosition.y = 0.0f;
                g_ScriptContext.effectMatrix.position.z = 0.0f;
                g_ScriptContext.effectPosition.z = 0.0f;
            }
            g_ScriptContext.effectFlags |= 2;
            break;
        case 10:
            if (g_ScriptContext.actor->partner) {
                MatrixRows m;
                Model_GetWorldMatrixById(&g_ScriptContext.actor->partner->model, *b, &m);
                g_ScriptContext.effectPosition.x = g_ScriptContext.effectMatrix.position.x =
                    m.position.x - g_ScriptContext.actor->partner->position.x;
                g_ScriptContext.effectPosition.y = g_ScriptContext.effectMatrix.position.y =
                    m.position.y - g_ScriptContext.actor->partner->position.y;
                g_ScriptContext.effectPosition.z = g_ScriptContext.effectMatrix.position.z =
                    m.position.z - g_ScriptContext.actor->partner->position.z;
                memcpy(&g_ScriptContext.effectMatrix, &g_ScriptContext.actor->partner->right, 0x40);
            } else {
                Vfpu_Mat4Identity(&g_ScriptContext.effectMatrix);
                g_ScriptContext.effectMatrix.position.x = 0.0f;
                g_ScriptContext.effectPosition.x = 0.0f;
                g_ScriptContext.effectMatrix.position.y = 0.0f;
                g_ScriptContext.effectPosition.y = 0.0f;
                g_ScriptContext.effectMatrix.position.z = 0.0f;
                g_ScriptContext.effectPosition.z = 0.0f;
            }
            g_ScriptContext.effectFlags |= 2;
            break;
        case 11:
            if (g_ScriptContext.actor && g_ScriptContext.actor->nearestTarget) {
                g_ScriptContext.effectPosition.x = g_ScriptContext.actor->nearestTarget->position.x + F(0);
                g_ScriptContext.effectPosition.y = g_ScriptContext.actor->nearestTarget->position.y + F(1);
                g_ScriptContext.effectPosition.z = g_ScriptContext.actor->nearestTarget->position.z + F(2);
                g_ScriptContext.effectFlags |= 1;
            } else {
                g_ScriptContext.effectPosition.x = g_ScriptContext.actor->position.x + F(0);
                g_ScriptContext.effectPosition.y = g_ScriptContext.actor->position.y + F(1);
                g_ScriptContext.effectPosition.z = g_ScriptContext.actor->position.z + F(2);
                g_ScriptContext.effectFlags |= 1;
            }
            break;
        case 12:
            if (g_ScriptContext.actor && g_ScriptContext.actor->nearestTarget) {
                Vec3WA p;
                Vec3WA t;
                Vec3WA scale;
                Vec3WA *pt = &t;
                Sub(t, g_ScriptContext.actor->nearestTarget->position, g_ScriptContext.actor->position);
                p = t;
                Normalize(t, p);
                p = t;
                {
                    Vec3WA *pos = &g_ScriptContext.actor->position;
                    Scale(scale, p, F(0));
                    Add(t, *pos, scale);
                }
                g_ScriptContext.effectPosition = t;
                g_ScriptContext.effectPosition.y += F(1);
                g_ScriptContext.effectFlags |= 1;
                break;
            }
            {
                float yaw = Actor_GetYaw(g_ScriptContext.actor);
                float px = g_ScriptContext.actor->position.x;
                g_ScriptContext.effectPosition.x = px + sinf(yaw) * F(0);
                g_ScriptContext.effectPosition.y = g_ScriptContext.actor->position.y + F(1);
                float pz = g_ScriptContext.actor->position.z;
                float cs = cosf(yaw);
                g_ScriptContext.effectPosition.z = pz + cs * F(0);
                g_ScriptContext.effectFlags |= 1;
            }
            break;
        }
        script->pc += 3;
        break;
    case 101:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        switch (*a) {
        case 0:
            g_ScriptContext.effectRotation.x = F(0) * 0.017453292f;
            g_ScriptContext.effectRotation.y = F(1) * 0.017453292f;
            g_ScriptContext.effectRotation.z = F(2) * 0.017453292f;
            break;
        case 1:
            if (g_ScriptContext.actor) {
                float yaw = Actor_GetYaw(g_ScriptContext.actor);
                g_ScriptContext.effectRotation.x = F(0) * 0.017453292f;
                g_ScriptContext.effectRotation.y = F(1) * 0.017453292f + yaw;
                g_ScriptContext.effectRotation.z = F(2) * 0.017453292f;
            } else {
                Vec3WA zero;
                zero.x = 0.0f;
                zero.y = 0.0f;
                zero.z = 0.0f;
                g_ScriptContext.effectRotation = zero;
            }
            break;
        case 2:
            if (g_ScriptContext.object) {
                g_ScriptContext.effectRotation.x = g_ScriptContext.object->rotation.x + F(0) * 57.29578f;
                g_ScriptContext.effectRotation.y = g_ScriptContext.object->rotation.y + F(1) * 57.29578f;
                g_ScriptContext.effectRotation.z = g_ScriptContext.object->rotation.z + F(2) * 57.29578f;
            } else {
                g_ScriptContext.effectRotation.x = 0.0f;
                g_ScriptContext.effectRotation.y = 0.0f;
                g_ScriptContext.effectRotation.z = 0.0f;
            }
            break;
        }
        script->pc += 3;
        break;
    case 102: {
        void *actor = Actor_FindByName((const char *)(script->pc + 1));
        int *p = script->pc;
        int len = strlen((const char *)(p + 1)) + 1;
        script->pc = AFTER_STRING(p, len, 1);
        if (actor) {
            g_ScriptContext.effectFlags &= ~3;
            g_ScriptContext.effectPosition.x = ((Actor *)actor)->position.x + F(0);
            g_ScriptContext.effectPosition.y = ((Actor *)actor)->position.y + F(1);
            g_ScriptContext.effectPosition.z = ((Actor *)actor)->position.z + F(2);
            g_ScriptContext.effectFlags |= 1;
        }
        script->pc += 3;
        break;
    }
    case 103: {
        FieldObj *fieldObj;
        int *p;
        int len;
        script->pc = Script_ReadOpOperand(script, pc, &a);
        fieldObj = FieldObj_FindByName((const char *)script->pc, *a);
        SkipString(script);
        if (fieldObj) {
            g_ScriptContext.effectFlags &= ~3;
            g_ScriptContext.effectPosition.x = fieldObj->position.x + F(0);
            g_ScriptContext.effectPosition.y = fieldObj->position.y + F(1);
            g_ScriptContext.effectPosition.z = fieldObj->position.z + F(2);
            g_ScriptContext.effectRotation.x = fieldObj->rotation.x;
            g_ScriptContext.effectRotation.y = fieldObj->rotation.y;
            g_ScriptContext.effectRotation.z = fieldObj->rotation.z;
            g_ScriptContext.effectFlags |= 1;
        }
        break;
    }
    case 104: {
        EffectView *effect;
        int id = pc[2];
        if (g_ScriptContext.effectFlags & 0x10) {
            effect = (EffectView *)FieldEffect_FindByKey2(id);
            g_ScriptContext.effectFlags &= ~0x10;
        } else {
            effect = (EffectView *)FieldEffect_FindById(id);
        }
        if (effect)
            Effect_RequestEnd(effect);
        script->pc += 3;
        break;
    }
    case 105: {
        EffectView *effect;
        int id = pc[2];
        if (g_ScriptContext.effectFlags & 0x10)
            effect = (EffectView *)FieldEffect_FindByKey2(id);
        else
            effect = (EffectView *)FieldEffect_FindById(id);
        if (effect)
            return 0;
        g_ScriptContext.effectFlags &= ~0x10;
        script->pc += 3;
        break;
    }
    case 106:
        g_ScriptContext.effectOptions |= script->pc[1];
        g_ScriptContext.effectFlags |= 4;
        script->pc += 2;
        break;
    case 107: {
        EffectView *effect;
        int id = pc[2];
        if (g_ScriptContext.effectFlags & 0x10) {
            effect = (EffectView *)FieldEffect_FindByKey2(id);
            g_ScriptContext.effectFlags &= ~0x10;
        } else {
            effect = (EffectView *)FieldEffect_FindById(id);
        }
        if (effect)
            effect->Set13(true);
        script->pc += 3;
        break;
    }
    case 108: {
        EffectView *effect;
        int id = pc[2];
        if (g_ScriptContext.effectFlags & 0x10) {
            effect = (EffectView *)FieldEffect_FindByKey2(id);
            g_ScriptContext.effectFlags &= ~0x10;
        } else {
            effect = (EffectView *)FieldEffect_FindById(id);
        }
        if (effect)
            effect->flags &= ~0x2000;
        script->pc += 3;
        break;
    }
    case 109: {
        int id = pc[1];
        if (g_ScriptContext.effectFlags & 0x10) {
            FieldEffect_DeleteByKey2(id);
            g_ScriptContext.effectFlags &= ~0x10;
        } else {
            FieldEffect_DeleteById(id);
        }
        script->pc += 2;
        break;
    }
    case 110: {
        EffectView *effect;
        int id = pc[1];
        if (g_ScriptContext.effectFlags & 0x10) {
            effect = (EffectView *)FieldEffect_FindByKey2(id);
            g_ScriptContext.effectFlags &= ~0x10;
        } else {
            effect = (EffectView *)FieldEffect_FindById(id);
        }
        if (effect)
            Effect_ClearTracksOf(effect);
        script->pc += 2;
        break;
    }
    case 111: {
        int *name = pc + 1;
        int len = strlen(script->str + 4) + 1;
        script->pc = AFTER_STRING(pc, len, 1);
        FieldEffect_DeleteFirstByActor((const char *)name, script->pc[0]);
        script->pc += 1;
        break;
    }
    case 112:
        g_ScriptContext.effectFlags |= 8;
        g_ScriptContext.effectKey = script->pc[1];
        script->pc += 2;
        break;
    case 113:
        g_ScriptContext.effectFlags |= 0x10;
        script->pc += 1;
        break;
    case 114:
        g_ScriptContext.effectFlags |= 0x20;
        g_ScriptContext.effectTime = (int)F(1);
        script->pc += 2;
        break;
    case 115:
        g_ScriptContext.effectOptions |= 1;
        g_ScriptContext.effectFlags |= 4;
        script->pc += 1;
        break;
    }
    return script->pc;
}
