#include "game/script_context.h"
#include "game/angle_funcs.h"
#include "game/mat4_funcs.h"
#include "game/vec.h"
#include "game/script.h"
#include "game/area_shape.h"
#include "game/vec_copy.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/actor_actions.h"
#include "game/field_scene_funcs.h"
#include "game/chara_data_funcs.h"
#include "game/area_shape_funcs.h"
#include "game/model_funcs.h"
#include "game/player_funcs.h"
#include "game/vec3_funcs.h"
#include "game/field_funcs.h"
#include "game/event_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/design_data_funcs.h"
#include "game/bg_field_funcs.h"
#include "game/field_effect_funcs.h"
#include "game/party_funcs.h"
#include "game/nav_grid_funcs.h"
#include "game/field_trigger_funcs.h"
#include "game/chara_id_funcs.h"
#include "game/script_funcs.h"
#include "game/chara_res_funcs.h"
#include "game/chara_funcs.h"
#include "game/motion_set_funcs.h"
#include "game/libc_funcs.h"
#include "game/vfpu_funcs.h"
#include "game/script_context_funcs.h"
#include "game/sound_funcs.h"
#include "game/my_room_funcs.h"
#include "game/servant_param_funcs.h"
#include "game/script_op_funcs.h"
#include "game/var_funcs.h"
#include "game/list_link_funcs.h"
#include "game/chara_param_funcs.h"
#include "game/script_context_globals.h"
#include "game/story_vars.h"

struct V3 {
    float x, y, z;

    V3() {}

    V3(float a, float b, float c) : x(a), y(b), z(c) {}

    V3(const V3 &o) : x(o.x), y(o.y), z(o.z) {}
} __attribute__((aligned(16)));

inline float Yaw(Vec3WA v)
{
    return sceVfpuScalarAtan2(v.x, v.z);
}

struct ANode {
    Actor *actor;
};

struct AList {
    char p[0x1C10];
};

struct ActorMgr {
    char p[0x910];
    AList lists[4];
};

struct Spawn {
    float pos[3];
    char pC[8];
    float rot;
};

struct Save {
    char p0[8];
    int playerId;
    int playerOutfit;
    char p10[0x14];
    int charaId;
    int servantCostume;
    char p2C[0xC];
    int chosenServantId;
    int chosenServantCostume;
    char p40[0xC84];

    union {
        char masterId[0x1DC];

        struct {
            short masterIdShort;
            short servantLevel;
        };
    };

    float pos[3];
    float rot;
    char servantParam[4];
};

struct GameState {
    int f0;
    unsigned int flags;
    char p8[8];
    int entryPoint;
};

extern "C" {
extern Save g_Save;
extern GameState g_GameState;

void CharaPack_SetAliasById(int, int *);
extern ActorMgr g_ActorMgr;

struct Marker {
    char p[0xC];
    Actor *actor;
};

struct Pt {
    int flags;
    V3 *pos;
};

void CharaPack_ReleaseByCharaId(int);

extern int D_08A2A248;
extern int D_08A2A24C;
void CharaPack_SetPosition(int, V3 *);
void CharaPack_SetRotation(int, V3 *);
void CharaPack_SetBattleEnemyId(int, int);
void CharaPack_SetScriptMarker(int, int);
void CharaPack_ReleaseByKind(int);
unsigned char CharaPack_GetAltData(int);
void CharaPack_ResetBySecondaryId(int);
extern char D_08A1DD78[1];
extern char D_08A1DD80[1];
extern int D_08B2964C;
void CharaPack_RequestNew(int, int);

struct Mark {
    char p[0x170];
    V3 pos;
};

extern char D_08A1DD88[1];
extern char D_08A1DD90[1];
void CharaPack_SaveTransformById(int);
void CharaPack_UnloadByCharaId(int);
void CharaPack_ReloadByName(const void *);

struct Attach {
    char p[0xF0];
    Actor *owner;
};

void CharaPack_Spawn(int, int, int, int, int, int, int, void *, int, int, int, int, int, int, int, int, int, int, int);
}

#define SKIP_STR(p)                                                                                                    \
    do {                                                                                                               \
        int *p_ = (p);                                                                                                 \
        int n_ = strlen(script->str) + 1;                                                                              \
        (p) = p_ + ((n_ + 3) & ~3) / 4;                                                                                \
    } while (0)

int *ScriptOp_Chara(Script *script)
{
    Actor *cur = 0;
    static Pos3W s_v0(0.0f, 0.0f, 0.0f);
    static Pos3W s_v1(0.0f, 0.0f, 0.0f);
    int *a;
    int *b;
    int *c;
    int *d;
    int *pc = script->pc;
    switch ((pc[0] >> 8) & 0xFF) {
    case 0: {
        Actor *act = Actor_FindByNameOrId((const char *)(pc + 1));
        pc = script->pc;
        script->res = (int)act;
        script->res2 = (int)act;
        int n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        script->pc = pc;
        break;
    }
    case 1: {
        Actor *act = Actor_FindTargetableByName((const char *)(pc + 1));
        pc = script->pc;
        script->res = (int)act;
        script->res2 = (int)act;
        int n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        script->pc = pc;
        break;
    }
    case 2: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        int ol2626 = *a;
        Actor *act = Actor_FindByKind(ol2626);
        script->res = (int)act;
        script->res2 = (int)act;
        break;
    }
    case 3: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Actor *act = (Actor *)*a;
        if (act)
            act->flags |= *b;
        break;
    }
    case 4: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = (Actor *)*a;
        if (act != 0) {
            const V3 *v_src = (V3 *)script->pc;
            V3 v;
            V3 *pk_v = &v;
            v.x = v_src->x;
            v.y = v_src->y;
            v.z = v_src->z;
            Actor_SetPosVec(act, &v);
            act->footprintDelay = 4;
        }
        script->pc += 3;
        break;
    }
    case 8: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = (Actor *)*a;
        V3 r;
        r.x = 0.0f;
        r.y = *(float *)script->pc * 0.017453292f;
        r.z = 0.0f;
        if (act != 0) {
            Actor_SetRotationVec(act, &r);
            Actor_SyncLookAt(act);
        }
        script->pc += 1;
        break;
    }
    case 9: {
        int aaaok;
        aaaok = 1;
        int azan = 0;
        int azid;
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        azid = Chara_FindIdByName((const char *)script->pc);
        if (CharaId_IsServant(azid) && g_Save.charaId != azid) {
            aaaok = 0;
        }
        if (0 != aaaok) {
            int ol50633;
            ol50633 = *c;
            azan = ol50633;
            if (azan == -1) {
                azan = 1;
            }
            Actor *act;
            act = Chara_LoadModel(
                1, *a, azid, *b, CharaParam_FindIndex(azid), 1, (int)((void *)0), azan, 0, -1, 1, 0, 0, 0, 0);
            if (act != 0) {
                act->flags = 0x800141 | act->flags;
                if (0x40 & g_GameState.flags) {
                    act->flags = act->flags & ~0x100;
                    if (CharaId_IsNpc(act->id)) {
                        act->flags = act->flags | 0x10000000;
                    }
                }
            }
        }
        SKIP_STR(script->pc);
        break;
    }
    case 14: {
        Actor *act = Actor_FindByName((const char *)(pc + 1));
        pc = script->pc;
        script->res = (int)act;
        script->res2 = (int)act;
        int n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        script->pc = pc;
        break;
    }
    case 15: {
        V3 pos;
        float *zzazd;
        Actor *to;
        to = 0;
        script->pc = Script_ReadOpOperand(script, pc, (int **)&zzazd);
        Actor *from;
        from = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        to = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        script->res = 0;
        script->res2 = 0;
        if (to && from) {
            Actor_GetPos(to, &pos);
            int r;
            r = Actor_TurnTowardPosition(from, &pos, *zzazd);
            script->res = (int)r;
            script->res2 = (int)r;
        }
        break;
    }
    case 16: {
        Actor *act = Actor_FindByName((const char *)(pc + 1));
        if (act && !Actor_IsMoveDone(act))
            return 0;
        pc = script->pc;
        int n = strlen((const char *)(pc + 1)) + 1;
        pc += ((3 + n) & ~3) / 4 + 1;
        script->pc = pc;
        break;
    }
    case 17: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        int m1;
        m1 = -1;
        int am2;
        am2 = -1;
        void *p1;
        p1 = 0;
        void *p2 = 0;
        int id1, id2;
        if (0 == *a) {
            id1 = g_Save.playerId;
            id2 = g_Save.charaId;
            p1 = &g_Save.masterId;
            p2 = &g_Save.servantParam;
            m1 = g_Save.playerOutfit;
            am2 = g_Save.servantCostume;
        } else {
            id1 = *c;
            int zol23916;
            zol23916 = *d;
            id2 = zol23916;
        }
        int k1;
        k1 = CharaParam_FindIndex(id1);
        int k2 = CharaParam_FindIndex(id2);
        if (id1 != -1) {
            int ol18552;
            ol18552 = 0;
            int ol27816 = *a;
            int ol75018;
            ol75018 = *a;
            ol18552 = ol75018;
            cur = Chara_LoadModel(ol27816, ol18552 * 2, id1, -1, k1, 1, (int)p1, 1, 1, m1, 1, 0, 0, 0, 0);
            if (cur != 0) {
                int ast = g_GameState.entryPoint;
                void *spawn = (void *)BgField_GetDesign();
                cur->flags |= 0x5000;
                if (*a == 1)
                    cur->flags |= 0x800000;
                if (0 == *a && (0x800 & g_GameState.flags)) {
                    V3 p;
                    p.x = g_Save.pos[0];
                    p.y = g_Save.pos[1];
                    p.z = g_Save.pos[2];
                    Actor_SetPosVec(cur, &p);
                    Actor_SetRotY(cur, g_Save.rot);
                    g_GameState.flags = g_GameState.flags & ~GAME_RESUME_POSITION;
                } else if (spawn != 0) {
                    if (*b != -1) {
                        int ol97982 = *b;
                        ast = ol97982;
                    }
                    Spawn *sp;
                    sp = (Spawn *)DesignData_FindStartMarker((DesignData *)spawn, ast);
                    if (0 != sp) {
                        Actor_SetPosVec(cur, (V3 *)sp->pos);
                        Actor_SetRotY(cur, sp->rot);
                    } else {
                        V3 z;
                        V3 *pk_z = &z;
                        Vec3_Set((Vec3 *)&z, 0.0f, 0.0f, 0.0f);
                        Actor_SetPosVec(cur, &z);
                        Actor_SetRotY(cur, 0.0f);
                    }
                }
                Actor_SyncLookAt(cur);
                cur->footprintDelay = 4;
                if ((g_GameState.flags & GAME_DUNGEON) && 0 == *a) {
                    V3 pos;
                    V3 *pk_pos = &pos;
                    Actor_GetPos(cur, &pos);
                    BgField_UpdateCurrentVisibility(&pos);
                }
            }
        }
        if (id2 == -1) {
            break;
        }
        int ol20890 = *a;
        int ol33155 = *a;
        Actor *act2 = Chara_LoadModel(ol20890, ol33155 * 2 + 1, id2, -1, k2, 1, (int)p2, 1, 1, am2, 1, 0, 0, 0, 0);
        if (0 == act2) {
            break;
        }
        if (g_GameState.flags & GAME_DUNGEON) {
            if (cur) {
                float r;
                r = Actor_GetYaw(cur);
                act2->leader = cur;
                V3 pos;
                V3 *pk_pos = &pos;
                cur->partner = act2;
                Actor_GetPos(cur, &pos);
                pos.x = pos.x - sinf(r) * 1.5f;
                pos.z = pos.z - cosf(r) * 1.5f;
                Actor_SetPosVec(act2, &pos);
                Actor_SetRotY(act2, r);
                Actor_SyncLookAt(act2);
                act2->flags |= 0x10000;
                act2->footprintDelay = 4;
            }
            if (g_GameState.flags & GAME_DUNGEON) {
                Chara_FillMp(act2, 1, 0);
            } else
                Chara_FillMp(act2, 0, 0);
            act2->flags = act2->flags | 0x801000;
        } else {
            Actor *o = (Actor *)Chara_GetSlot(id2);
            Chara_FillMp(act2, 0, 0);
            if (o != 0) {
                Actor_ShowByName((const char *)o, 0);
            }
        }
        break;
    }
    case 18: {
        V3 v;
        float *t;
        script->pc = Script_ReadOpOperand(script, pc, (int **)&t);
        const V3 *v_src = (V3 *)script->pc;
        v.x = v_src->x;
        v.y = v_src->y;
        v.z = v_src->z;
        script->pc += 3;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_MoveTo(act, &v, *t);
        break;
    }
    case 19: {
        float *t;
        script->pc = Script_ReadOpOperands2(script, pc, &a, (int **)&t);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (!act)
            break;
        void *spawn = (void *)BgField_GetDesign();
        if (!spawn)
            break;
        Spawn *sp = (Spawn *)DesignData_FindStartMarker((DesignData *)spawn, *a);
        if (sp == 0)
            break;
        Actor_MoveTo(act, (V3 *)sp->pos, *t);
        break;
    }
    case 20: {
        Actor *act;
        int mask = 0;
        script->pc = Script_ReadOpOperand(script, pc, &a);
        act = Actor_FindByName((const char *)script->pc);
        int *base = script->pc;
        int count = strlen((const char *)base) + 1;
        count += 3;
        mask = ~3;
        script->pc = base + (count & mask) / 4;
        if (!act) {
            break;
        }
        void *spawn;
        spawn = (void *)BgField_GetDesign();
        if (!spawn) {
            break;
        }
        int ol46790;
        int zaol41939;
        ol46790 = 0;
        zaol41939 = 0;
        int aol99254;
        aol99254 = *a;
        ol46790 = aol99254;
        zaol41939 = ol46790;
        Spawn *sp;
        sp = (Spawn *)DesignData_FindStartMarker((DesignData *)spawn, zaol41939);
        if (!sp) {
            break;
        }
        Actor_SetPosVec(act, (V3 *)sp->pos);
        Actor_SetRotY(act, sp->rot);
        Actor_UpdateGround(act);
        Actor_SyncLookAt(act);
        act->moveFlags &= mask;
        act->footprintDelay = 4;
        act->moving = 0;
        break;
    }
    case 21: {
        float *t;
        script->pc = Script_ReadOpOperands2(script, pc, &a, (int **)&t);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        script->res = 0;
        script->res2 = 0;
        if (!act)
            break;
        void *spawn = (void *)BgField_GetDesign();
        if (spawn == 0)
            break;
        Spawn *sp = (Spawn *)DesignData_FindStartMarker((DesignData *)spawn, *a);
        if (!sp)
            break;
        int r = Actor_TurnToRad(act, sp->rot, *t);
        script->res = (int)r;
        script->res2 = (int)r;
        break;
    }
    case 22:
        ScriptOp_PlayMotionOf(script, 0, 1, 0);
        break;
    case 23:
        ScriptOp_PlayMotionOf(script, 1, 1, 0);
        break;
    case 24: {
        Actor *act = Actor_FindByName((const char *)(pc + 1));
        if (act != 0) {
            if (!(act->motionSet->flags & 2))
                return 0;
            pc = script->pc;
            int n = strlen((const char *)(pc + 1)) + 1;
            pc += ((n + 3) & ~3) / 4 + 1;
            script->pc = pc;
        } else {
            pc = script->pc;
            int n = strlen((const char *)(pc + 1)) + 1;
            pc += ((n + 3) & ~3) / 4 + 1;
            script->pc = pc;
        }
        break;
    }
    case 25: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act)
            Actor_SetAction(act, *a, 1);
        SKIP_STR(script->pc);
        break;
    }
    case 26: {
        Actor_ShowByName((const char *)(pc + 1), 0);
        pc = script->pc;
        int n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        script->pc = pc;
        break;
    }
    case 27: {
        Actor_ShowByName((const char *)(pc + 1), 1);
        pc = script->pc;
        int n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        script->pc = pc;
        break;
    }
    case 28: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act != 0)
            Actor_SetHands(act, *a, *b, 0);
        SKIP_STR(script->pc);
        break;
    }
    case 29: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByKind(*a);
        if (act) {
            act->spawnPos.x = ((float *)script->pc)[0];
            act->spawnPos.y = ((float *)script->pc)[1];
            act->spawnPos.z = ((float *)script->pc)[2];
            act->homeRange = ((float *)script->pc)[3];
        }
        script->pc += 4;
        break;
    }
    case 30: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        SKIP_STR(script->pc);
        break;
    }
    case 31: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act) {
            Actor_StartFade(act, *a, *b, *c);
        }
        SKIP_STR(script->pc);
        break;
    }
    case 32: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (BgField_GetNavigation() && act) {
            AreaShape *e = AreaShape_FindByGroup(*a);
            if (e) {
                V3 pos;
                V3 *pk_pos = &pos;
                Actor_GetPos(act, &pos);
                int d =
                    NavGrid_GetDistance((NavGrid *)BgField_GetNavigation(), &pos, (const void *)(*(int *)&e->shape)) -
                    *b;
                script->res = d;
                script->res2 = d;
            } else {
                script->res = 99999;
                script->res2 = 99999;
            }
        }
        SKIP_STR(script->pc);
        break;
    }
    case 33: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act) {
            act->motionMode = *a;
            act->primaryAction = ACTION_IDLE;
            act->flags |= 2;
        }
        SKIP_STR(script->pc);
        break;
    }
    case 34: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act != 0) {
            act->stateFlags |= *a;
        }
        SKIP_STR(script->pc);
        break;
    }
    case 35: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act)
            act->stateFlags &= ~*a;
        SKIP_STR(script->pc);
        break;
    }
    case 36:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        CharaPack_SetAliasById(*a, script->pc);
        SKIP_STR(script->pc);
        break;
    case 37: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act != 0)
            act->flags |= *a;
        SKIP_STR(script->pc);
        break;
    }
    case 38: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act)
            act->flags &= ~*a;
        SKIP_STR(script->pc);
        break;
    }
    case 39: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act)
            act->options &= ~*a;
        SKIP_STR(script->pc);
        break;
    }
    case 40:
        script->pc = pc + 1;
        Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        script->pc += 1;
        break;
    case 41: {
        script->pc += 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_SetLookAtMode(act, *script->pc);
        script->pc += 1;
        break;
    }
    case 42: {
        script->pc = pc + 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_SetLookAtRange(act, *(float *)script->pc);
        script->pc += 1;
        break;
    }
    case 43: {
        int zaaazzk = 0;
        Actor *act = 0;
        script->pc = 1 + script->pc;
        act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        zaaazzk = *script->pc;
        script->pc = 1 + script->pc;
        if (!act) {
            break;
        }
        void *spawn;
        spawn = (void *)BgField_GetDesign();
        if (spawn == 0) {
            break;
        }
        Spawn *sp;
        sp = (Spawn *)DesignData_FindStartMarker((DesignData *)spawn, zaaazzk);
        if (0 == sp) {
            break;
        }
        Actor_LookAtPoint(act, sp->pos[0], sp->pos[1], sp->pos[2]);
        break;
    }
    case 44: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByKind(*a);
        if (act)
            act->arriveDistance = *(float *)script->pc;
        script->pc = script->pc + 1;
        break;
    }
    case 45:
        script->pc = pc + 1;
        Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        break;
    case 46:
        script->pc = 1 + pc;
        Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        break;
    case 47: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_SelectFace(act, *a);
        break;
    }
    case 48: {
        Actor *act;
        act = 0;
        script->pc = Script_ReadOpOperand(script, pc, &a);
        act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act == 0) {
            break;
        }
        void *p;
        p = DesignData_FindMarkerByData((DesignData *)BgField_GetDesign(), *a);
        if (p == 0) {
            break;
        }
        Marker *m;
        m = (Marker *)AreaShape_FindByShape(p);
        if (m)
            m->actor = act;
        Actor_GetPos(act, (V3 *)p);
        break;
    }
    case 49: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_ShowWeapon(act, *a, *b);
        break;
    }
    case 50: {
        int i;
        for (i = 0; i < 4; i++) {
            ANode *n;
            AList *l = &g_ActorMgr.lists[i];
            for (n = (ANode *)ListLink_GetNext(l); n != (ANode *)l; n = (ANode *)ListLink_GetNext(n)) {
                Actor *act = n->actor;
                if (act->flags & 0x80008) {
                    act->flags &= ~0x80008;
                    act->primaryAction = ACTION_IDLE;
                    act->flags |= 2;
                    act->motionSet->flags &= ~1;
                    Actor_SetMotionBlend(act, 0.16f);
                }
                act->flags &= ~0x4000000;
                Actor_ResumeLookAt(act);
            }
        }
        script->pc += 1;
        break;
    }
    case 51: {
        int i;
        for (i = 0; i < 4; i++) {
            AList *l = &g_ActorMgr.lists[i];
            ANode *n;
            n = 0;
            for (n = (ANode *)ListLink_GetNext(l); n != (ANode *)l; n = (ANode *)ListLink_GetNext(n)) {
                Actor *act = n->actor;
                Actor_GetPos(act, &(*(V3 *)&act->returnPos));
                act->returnPitch = 0.0f;
                act->returnYaw = Actor_GetYaw(act);
                act->returnRoll = 0.0f;
            }
        }
        script->pc += 1;
        break;
    }
    case 52: {
        float *t;
        script->pc = Script_ReadOpOperand(script, pc, (int **)&t);
        int i;
        i = 0;
        for (i = 0; i < 4; i++) {
            AList *l = &g_ActorMgr.lists[i];
            ANode *n;
            n = 0;
            for (n = (ANode *)ListLink_GetNext(l); n != (ANode *)l; n = (ANode *)ListLink_GetNext(n)) {
                Actor *act;
                act = n->actor;
                if ((act->flags & 0x11) == 0x11) {
                    if (Actor_TurnToRad(act, act->returnYaw, *t))
                        Actor_SetAction(act, ACTION_TURN_SCRIPTED, 0);
                    else
                        Actor_SetAction(act, ACTION_IDLE, 0);
                    Actor_SetMotionBlend(act, 0.16f);
                    act->flags &= ~0x10;
                }
            }
        }
        break;
    }
    case 53: {
        script->pc = pc + 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_StartLookAtMode(act, *script->pc);
        script->pc += 1;
        break;
    }
    case 54: {
        Actor *who;
        who = 0;
        script->pc = 1 + script->pc;
        who = 0;
        Actor *tgt;
        tgt = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        who = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (!tgt || !who) {
            break;
        }
        V3 p, q;
        V3 *out = &q;
        Actor_GetHeadPos(who, &p);
        Vec3_Copy(out, &p);
        Actor_LookAtActor(tgt, out, who->id);
        break;
    }
    case 55: {
        Actor *who;
        who = 0;
        float *aaat;
        Actor *tgt;
        tgt = 0;
        script->pc = Script_ReadOpOperand(script, pc, (int **)&aaat);
        tgt = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        who = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (!who || !tgt) {
            break;
        }
        Vec3WA d;
        Vec3WA pa, pb;
        Actor_GetPos(tgt, (V3 *)&pa);
        Actor_GetPos(who, (V3 *)&pb);
        float azazdiff;
        Vec3_Sub((int)((V3 *)&pb), (Vec3 *)&d, (V3 *)&pa);
        azazdiff = 0;
        pa = d;
        azazdiff = Angle_AbsDiffRad(sceVfpuScalarAtan2(pa.x, pa.z), tgt->returnYaw);
        script->res = 0;
        script->res2 = 0;
        if (fabs(azazdiff) > 1.0471976f) {
            int r;
            r = Actor_TurnTowardPosition(tgt, (V3 *)&pb, *aaat);
            script->res = (int)r;
            script->res2 = (int)r;
        }
        break;
    }
    case 56: {
        Actor *who;
        who = 0;
        script->pc = 1 + script->pc;
        who = 0;
        Actor *tgt;
        tgt = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        who = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (!tgt || !who) {
            break;
        }
        V3 p, q;
        V3 *out = &q;
        Actor_GetHeadPos(who, &p);
        Vec3_Copy(out, &p);
        Actor_StartLookAtActor(tgt, out, who->id);
        break;
    }
    case 57: {
        script->pc = pc + 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_EnableLookPitch(act);
        break;
    }
    case 58: {
        script->pc = pc + 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_DisableLookPitch(act);
        break;
    }
    case 60: {
        script->pc = pc + 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_EnableLookYaw(act);
        break;
    }
    case 61: {
        script->pc = pc + 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_DisableLookYaw(act);
        break;
    }
    case 62: {
        script->pc += 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_ClearLookAtHold(act);
        break;
    }
    case 63: {
        script->pc = pc + 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act != 0)
            Actor_SetLookAtHold(act);
        break;
    }
    case 64: {
        script->pc = 1 + pc;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act != 0)
            Actor_EnableLookBody(act);
        break;
    }
    case 65: {
        script->pc = pc + 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_DisableLookBody(act);
        break;
    }
    case 66: {
        script->pc = pc + 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_DisableLookAt(act);
        break;
    }
    case 67: {
        script->pc = pc + 1;
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act) {
            Actor_EnableLookAt(act);
        }
        break;
    }
    case 68:
        ScriptOp_PlayMotionOf(script, 0, 0, 0);
        break;
    case 69:
        ScriptOp_PlayMotionOf(script, 1, 0, 0);
        break;
    case 70: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByKind(*a);
        if (act)
            act->aiGoal = *script->pc;
        script->pc += 1;
        break;
    }
    case 71:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        break;
    case 72: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act)
            Actor_SetBlinkMode(act, *a);
        SKIP_STR(script->pc);
        break;
    }
    case 73: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        int ol2626 = *a;
        Actor *act;
        act = Actor_FindByKind(ol2626);
        if (act)
            act->respawnEvent = *b;
        break;
    }
    case 74:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        ActorMgr_SetNoCollideOthers(Actor_FindByName((const char *)script->pc), *a, *b);
        SKIP_STR(script->pc);
        break;
    case 75:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        ActorMgr_RequestHidden(Actor_FindByName((const char *)script->pc), *a, *b);
        SKIP_STR(script->pc);
        break;
    case 76:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        int ol70966 = *a;
        ActorMgr_SetFlags(ol70966, 4, *b);
        break;
    case 77:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        ActorMgr_ClearFlags(*a, 4, *b);
        break;
    case 78: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act != 0) {
            act->aiEvents |= *a;
        }
        SKIP_STR(script->pc);
        break;
    }
    case 79: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act;
        act = Actor_FindByName((const char *)script->pc);
        if (act)
            act->aiEvents &= ~*a;
        SKIP_STR(script->pc);
        break;
    }
    case 80:
        script->pc = pc + 1;
        break;
    case 81: {
        Actor *act;
        act = Actor_FindByName((const char *)(1 + pc));
        int *name;
        if (act != 0) {
            ScriptContext_SetActor(act);
            pc = script->pc;
            name = pc + 1;
        } else {
            ScriptContext_SetActor(0);
            pc = script->pc;
            name = pc + 1;
        }
        int aaazazan;
        aaazazan = strlen((const char *)name) + 1;
        pc += ((aaazazan + 3) & ~3) / 4 + 1;
        script->pc = pc;
        break;
    }
    case 82: {
        float *t;
        script->pc = Script_ReadOpOperand(script, pc, (int **)&t);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        Pt *m = (Pt *)AreaShape_FindById((int)FieldTrigger_GetCurrentId());
        script->res = 0;
        script->res2 = 0;
        if (!m || !act) {
            break;
        }
        int r = Actor_TurnTowardPosition(act, m->pos, *t);
        script->res = (int)r;
        script->res2 = (int)r;
        break;
    }
    case 83: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act) {
            Chara_SetParamLevel(act, *a);
        }
        break;
    }
    case 84: {
        int i;
        for (i = 0; i < 4; i++) {
            AList *l = &g_ActorMgr.lists[i];
            ANode *n;
            for (n = (ANode *)ListLink_GetNext(l); n != (ANode *)l; n = (ANode *)ListLink_GetNext(n)) {
                if (n->actor)
                    Actor_SuspendLookAt(n->actor);
            }
        }
        script->pc += 1;
        break;
    }
    case 85: {
        Actor *act = Actor_FindByName((const char *)(pc + 1));
        pc = script->pc;
        int n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        script->pc = pc;
        if (act)
            Actor_ClearFollow(act);
        break;
    }
    case 86: {
        if (!Actor_IsFollowDone(Actor_FindByName((const char *)(pc + 1))))
            return 0;
        pc = script->pc;
        int n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        script->pc = pc;
        break;
    }
    case 87: {
        Actor *act;
        int *zq;
        zq = 0;
        act = Actor_FindByName((const char *)(pc + 1));
        zq = script->pc;
        int zn;
        zn = strlen((const char *)(1 + zq)) + 1;
        zq += ((zn + 3) & ~3) / 4 + 1;
        int zzzaam;
        script->pc = zq;
        zzzaam = strlen(script->str) + 1;
        script->pc = zq + ((3 + zzzaam) & ~3) / 4;
        if (0 != act) {
            Actor_SetPosByName(act, (const char *)zq, *(float *)script->pc, script->pc[1]);
        }
        script->pc = 2 + script->pc;
        break;
    }
    case 88: {
        int zaazzan;
        Actor *act;
        int mask = 0;
        act = Actor_FindByName((const char *)(pc + 1));
        pc = script->pc;
        zaazzan = strlen((const char *)(1 + pc)) + 1;
        zaazzan += 3;
        mask = ~3;
        pc += (zaazzan & ~3) / 4 + 1;
        script->pc = pc;
        if (act != 0) {
            const V3 *v_src;
            v_src = 0;
            V3 v;
            v_src = (V3 *)script->pc;
            V3 *pk_v;
            pk_v = &v;
            pk_v = 0;
            v.x = v_src->x;
            v.y = v_src->y;
            v.z = v_src->z;
            Actor_SetPosVec(act, &v);
            Actor_SetRotY(act, ((float *)script->pc)[3] * 0.017453292f);
            Actor_UpdateGround(act);
            Actor_SyncLookAt(act);
            act->moveFlags &= mask;
            act->footprintDelay = 4;
            act->moving = 0;
        }
        script->pc += 4;
        break;
    }
    case 89: {
        float *at;
        script->pc = Script_ReadOpOperand(script, pc, (int **)&at);
        Actor *act;
        act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act) {
            const V3 *v_src;
            v_src = (V3 *)script->pc;
            V3 v;
            v.x = v_src->x;
            v.y = v_src->y;
            v.z = v_src->z;
            Actor_MoveTo(act, &v, *at);
        }
        script->pc += 3;
        break;
    }
    case 90: {
        float *t1;
        float *zt2;
        script->pc = Script_ReadOpOperands2(script, pc, (int **)&t1, (int **)&zt2);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        script->res = 0;
        script->res2 = 0;
        if (!act)
            break;
        int r = Actor_TurnToRad(act, *t1 * 0.017453292f, *zt2);
        script->res = (int)r;
        script->res2 = (int)r;
        break;
    }
    case 91: {
        float *t;
        script->pc = Script_ReadOpOperand(script, pc, (int **)&t);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act) {
            const V3 *v_src = (V3 *)script->pc;
            V3 v;
            V3 *pk_v = &v;
            v.x = v_src->x;
            v.y = v_src->y;
            v.z = v_src->z;
            Vec3_AddTo((Vec3W *)&v, (Vec3W *)(&(*(V3 *)&act->position)));
            Actor_MoveTo(act, &v, *t);
        }
        script->pc += 3;
        break;
    }
    case 92: {
        float *t1;
        float *zt2;
        script->pc = Script_ReadOpOperands2(script, pc, (int **)&t1, (int **)&zt2);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        script->res = 0;
        script->res2 = 0;
        if (!act)
            break;
        int r = Actor_TurnToRad(act, Actor_GetYaw(act) + *t1 * 0.017453292f, *zt2);
        script->res = (int)r;
        script->res2 = (int)r;
        break;
    }
    case 93: {
        float *t;
        script->pc = Script_ReadOpOperands2(script, pc, &a, (int **)&t);
        Actor *act;
        act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        void *spawn;
        spawn = (void *)BgField_GetDesign();
        script->res = 0;
        script->res2 = 0;
        if (!spawn || !act) {
            break;
        }
        int ol9409;
        ol9409 = 0;
        int ol23429;
        ol9409 = *a;
        ol23429 = ol9409;
        Spawn *sp;
        sp = (Spawn *)DesignData_FindStartMarker((DesignData *)spawn, ol23429);
        if (0 == sp) {
            break;
        }
        int r;
        r = Actor_TurnTowardPosition(act, (V3 *)sp->pos, *t);
        script->res = (int)r;
        script->res2 = (int)r;
        break;
    }
    case 94: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act) {
            act->aiEvents |= 0x800000;
            act->aiEventId = *a;
        }
        break;
    }
    case 95: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            act->patrolPoint = *a;
        break;
    }
    case 96:
        ActorMgr_ClearInvisible();
        script->pc = script->pc + 1;
        break;
    case 97:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        ActorMgr_DisableLookAt(*a);
        break;
    case 98:
        ScriptOp_PlayMotionOf(script, 0, 1, 1);
        break;
    case 99:
        ScriptOp_PlayMotionOf(script, 1, 1, 1);
        break;
    case 100:
        ScriptOp_PlayMotionOf(script, 0, 0, 1);
        break;
    case 101:
        ScriptOp_PlayMotionOf(script, 1, 0, 1);
        break;
    case 102:
        Actor_ResetPlayerTriggerZone();
        script->pc += 1;
        break;
    case 103: {
        Actor *a1 = Actor_FindByName((const char *)(pc + 1));
        pc = script->pc;
        int n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        script->pc = pc;
        Actor *a2;
        a2 = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (!a1 || !a2)
            break;
        a1->partner = a2;
        a2->leader = a1;
        a1->flags |= 0x4000;
        a1->flags |= 0x10000;
        break;
    }
    case 104: {
        Actor *act = Actor_FindByName((const char *)(pc + 1));
        pc = script->pc;
        int n = strlen((const char *)(pc + 1)) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        script->pc = pc;
        if (act) {
            Actor_SetPosVec(act, &(*(V3 *)&act->returnPos));
            Actor_SetRotY(act, act->returnYaw);
            act->footprintDelay = 4;
        }
        break;
    }
    case 105: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Actor *act = Actor_FindByName((const char *)script->pc);
        SKIP_STR(script->pc);
        if (act)
            Actor_SetHair(act, *a, *b);
        break;
    }
    case 106: {
        int n = strlen(script->str + 4) + 1;
        pc += ((n + 3) & ~3) / 4 + 1;
        script->pc = pc;
        break;
    }
    case 107:
        script->pc = Script_ReadOpOperand(script, pc, &a);
        int ol5559 = *a;
        ActorMgr_SetNoCollideEnemies(ol5559);
        break;
    case 108: {
        Actor *r = (Actor *)Party_IsDown();
        script->res = (int)r;
        script->res2 = (int)r;
        script->pc += 1;
        break;
    }
    case 109: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act) {
            Actor_StartFadeFrom(act, *a, *b, *c, *d);
        }
        SKIP_STR(script->pc);
        break;
    }
    case 110: {
        int id = g_Save.charaId;
        if (id != -1) {
            int k = CharaParam_FindIndex(id);
            void *pp = g_Save.servantParam;
            void *x = Actor_FindById(id);
            if (x)
                Chara_ReleaseResources((Actor *)x, 1);
            void *y = CharaData_Find(id);
            if (y)
                CharaData_Free((CharacterData *)y);
            CharaPack_ReleaseByCharaId(id);
            CharaPack_Spawn(0, 1, id, 1, -1, k, 1, pp, 1, 1, g_Save.servantCostume, 1, -1, 0, 0, 0, 0, 0, 0);
        }
        script->pc += 1;
        break;
    }
    case 111: {
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        script->pc = Script_ReadOperand(script, script->pc, &d);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act)
            Actor_StartTint(act, *a, *b, *c, *d);
        SKIP_STR(script->pc);
        break;
    }
    case 112: {
        int kind;
        kind = pc[2];
        int x;
        x = pc[4];
        int zy;
        int zm;
        zm = pc[6];
        zy = pc[8];
        int aazflag = pc[10];
        script->pc += 11;
        int zzid;
        zzid = Chara_FindIdByName((const char *)script->pc);
        int zok = 1;
        if (CharaId_IsServant(zzid) && g_Save.charaId != zzid) {
            zok = 0;
        }
        int n = zm;
        if (zok != 0) {
            int f;
            f = aazflag != 0;
            if (-1 == zm) {
                n = 1;
            }
            if (g_ScriptContext.spawnVariant < 0) {
                CharaPack_Spawn(1, kind, zzid, 4, x, CharaParam_FindIndex(zzid), 1, 0, n, 0, zy, 1, -1, 0, 0, 0, 0, 0,
                    (unsigned char)f);
            } else {
                CharaPack_Spawn(1, kind, zzid, 4, x, CharaParam_FindIndex(zzid), 1, 0, n, 0, zy,
                    g_ScriptContext.spawnVariant, -1, 0, 0, 0, 0, 0, (unsigned char)f);
                g_ScriptContext.spawnVariant = -1;
            }
        }
        SKIP_STR(script->pc);
        break;
    }
    case 113: {
        int kind;
        kind = pc[2];
        int zr1;
        zr1 = pc[4];
        int azid1;
        azid1 = pc[6];
        int ab2 = pc[8];
        int c10;
        c10 = pc[10];
        int mode2;
        int id2, m1, am2;
        int d12;
        d12 = pc[12];
        script->pc += 13;
        int f;
        void *p1 = 0;
        f = 0;
        void *p2;
        p2 = 0;
        int mode1;
        if (0 == kind) {
            azid1 = g_Save.playerId;
            id2 = g_Save.charaId;
            p1 = &g_Save.masterId;
            p2 = &g_Save.servantParam;
            m1 = g_Save.playerOutfit;
            am2 = g_Save.servantCostume;
            mode1 = 0;
            int secondMode = 1;
            mode2 = secondMode;
        } else {
            id2 = ab2;
            am2 = d12;
            m1 = c10;
            mode2 = 3;
            mode1 = 2;
            if (azid1 != -1) {
                D_08A2A248 = azid1;
            }
            if (id2 != -1) {
                D_08A2A24C = id2;
            }
            f = 1;
        }
        int k1;
        k1 = CharaParam_FindIndex(azid1);
        int ak2;
        ak2 = CharaParam_FindIndex(id2);
        if (-1 != azid1) {
            void *fl;
            fl = (void *)Field_Get();
            if (fl == 0) {
                CharaPack_Spawn(kind, kind * 2, azid1, mode1, -1, k1, 1, p1, 1, 1, m1, 1, zr1, 0, 0, 0, 0, 0, f);
            } else if (FieldScene_GetAreaId((FieldScene *)fl) == 0x45) {
                CharaPack_Spawn(kind, 2 * kind, azid1, mode1, -1, k1, 1, p1, 1, 1, m1, 2, zr1, 0, 0, 0, 0, 0, f);
            } else {
                CharaPack_Spawn(kind, 2 * kind, azid1, mode1, -1, k1, 1, p1, 1, 1, m1, 1, zr1, 0, 0, 0, 0, 0, f);
            }
        }
        if (id2 != -1) {
            CharaPack_Spawn(kind, kind * 2 + 1, id2, mode2, -1, ak2, 1, p2, 1, 1, am2, 1, -1, 0, 0, 0, 0, 0, f);
        }
        break;
    }
    case 114: {
        float r = *(float *)(pc + 1);
        int *name = pc + 2;
        Actor *act;
        act = Actor_FindByName((const char *)name);
        if (act)
            Actor_SetScale(act, r);
        int *p = script->pc + 2;
        script->pc = p;
        int n = strlen((const char *)name) + 1;
        script->pc = p + ((3 + n) & ~3) / 4;
        break;
    }
    case 115: {
        int *name = pc + 1;
        int n = strlen((const char *)name) + 1;
        script->pc = pc + ((n + 3) & ~3) / 4;
        int *p = script->pc;
        int k;
        k = p[1];
        float x = ((float *)p)[2];
        float y = ((float *)p)[3];
        float z = ((float *)p)[4];
        int w = p[5];
        float q = ((float *)p)[6];
        Actor *act = Actor_FindByName((const char *)name);
        if (act)
            MotionSet_PlayRange(act->motionSet, -1, k, 1, w, 0, y, z, x, q);
        script->pc += 7;
        break;
    }
    case 116:
        if (!CharaRes_AllReady())
            return 0;
        script->pc += 1;
        break;
    case 117: {
        int v = pc[2];
        script->pc = pc + 3;
        Actor_SetNoCollideByName((const char *)script->pc, v);
        SKIP_STR(script->pc);
        break;
    }
    case 118: {
        int *name = pc + 1;
        int n = strlen(script->str + 4) + 1;
        script->pc = pc + ((n + 3) & ~3) / 4;
        int v = script->pc[1];
        Actor *act = Actor_FindByName((const char *)name);
        if (act != 0) {
            Actor_SetEyeTexture(act, v);
            Actor_UpdateMouth(act);
        }
        script->pc += 2;
        break;
    }
    case 119: {
        int *name = pc + 1;
        int n = strlen(script->str + 4) + 1;
        script->pc = pc + ((n + 3) & ~3) / 4;
        int v = script->pc[1];
        Actor *act = Actor_FindByName((const char *)name);
        if (act) {
            Actor_SetMouthTexture(act, v);
            Actor_UpdateMouth(act);
        }
        script->pc += 2;
        break;
    }
    case 120: {
        int v1 = pc[2];
        int av2 = pc[4];
        int av3 = pc[6];
        int v4 = pc[8];
        script->pc = pc + 9;
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act)
            Actor_StartOverlay(act, v1, av2, av3, v4);
        SKIP_STR(script->pc);
        break;
    }
    case 121: {
        Actor_FindByName((const char *)(pc + 1));
        SKIP_STR(script->pc);
        break;
    }
    case 122: {
        int v;
        v = pc[2];
        Actor *act = Actor_FindByName((const char *)(3 + pc));
        if (act != 0) {
            int a18 = act->group;
            int slot = act->kind;
            int id = act->id;
            int aaa24 = act->linkId;
            int k = CharaParam_FindIndex(id);
            int mode;
            mode = -1;
            void *pp;
            pp = 0;
            V3 pos, rot;
            Vec3_CopyIfSet(&pos, Actor_BackupPos(act));
            Vec3_CopyIfSet(&rot, Actor_GetRotation(act));
            void *y;
            Chara_ReleaseResources(act, 1);
            y = CharaData_Find(id);
            if (0 != y) {
                CharaData_Free((CharacterData *)y);
            }
            if (!slot) {
                pp = g_Save.masterId;
                g_Save.playerOutfit = v;
                mode = 0;
            } else if (slot == 1) {
                pp = g_Save.servantParam;
                g_Save.servantCostume = v;
                mode = 1;
            } else if (2 == slot) {
                mode = 2;
            } else if (slot == 3) {
                mode = 3;
            } else if (slot > 3) {
                mode = 4;
            }
            CharaPack_ReleaseByCharaId(id);
            CharaPack_Spawn(a18, slot, id, mode, aaa24, k, 1, pp, 1, 1, v, 1, -1, 0, 0, 0, 0, 0, 0);
            CharaPack_SetPosition(slot, &pos);
            CharaPack_SetRotation(slot, &rot);
        }
        script->pc = script->pc + 3;
        SKIP_STR(script->pc);
        break;
    }
    case 123: {
        float x;
        x = ((float *)pc)[1];
        float z;
        float y;
        y = ((float *)pc)[2];
        z = ((float *)pc)[3];
        float azr;
        azr = ((float *)pc)[4];
        int *name = pc + 5;
        script->pc = name;
        Actor *act;
        act = Actor_FindByName((const char *)script->pc);
        int *p = script->pc;
        int n = strlen((const char *)name) + 1;
        script->pc = p + ((n + 3) & ~3) / 4;
        if (act) {
            V3 *pk_v;
            V3 v;
            Vec3_Set((Vec3 *)&v, x, y, z);
            pk_v = &v;
            Actor_TurnTowardPosition(act, &v, azr);
        }
        break;
    }
    case 124: {
        float x = ((float *)pc)[2];
        float y;
        y = ((float *)pc)[4];
        float z = ((float *)pc)[6];
        if (Actor_FindByName((const char *)(pc + 7)))
            Actor_LookAtPoint(cur, x, y, z);
        script->pc += 7;
        SKIP_STR(script->pc);
        break;
    }
    case 125: {
        int *first = pc + 1;
        int zaazn;
        zaazn = strlen(4 + script->str) + 1;
        Actor *a1;
        a1 = 0;
        pc += ((zaazn + 3) & ~3) / 4 + 1;
        a1 = 0;
        script->pc = pc;
        a1 = 0;
        Actor *a2;
        a1 = Actor_FindByName((const char *)first);
        a2 = Actor_FindByName((const char *)pc);
        if (a1 && a2) {
            float *p;
            p = (float *)Actor_BackupPos(a2);
            Actor_LookAtPoint(cur, p[0], p[1], p[2]);
        }
        SKIP_STR(script->pc);
        break;
    }
    case 126: {
        int k = pc[2];
        script->pc = pc + 3;
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act) {
            void *spawn = (void *)BgField_GetDesign();
            if (spawn != 0) {
                Spawn *sp = (Spawn *)DesignData_FindStartMarker((DesignData *)spawn, k);
                if (sp) {
                    Actor_SetPosVec(act, (V3 *)sp->pos);
                    Actor_SetRotY(act, sp->rot);
                    if (act->partner) {
                        float r = Actor_GetYaw(act);
                        V3 pos;
                        V3 *pk_pos = &pos;
                        Actor_GetPos(act, &pos);
                        pos.x -= sinf(r) * 1.5f;
                        pos.z -= cosf(r) * 1.5f;
                        Actor_SetPosVec(act->partner, &pos);
                        Actor_SetRotY(act->partner, r);
                    }
                }
            }
        }
        SKIP_STR(script->pc);
        break;
    }
    case 127: {
        float x = ((float *)pc)[1];
        float y = ((float *)pc)[2];
        float z = ((float *)pc)[3];
        float r = ((float *)pc)[4];
        int *name1 = pc + 5;
        script->pc = name1;
        SKIP_STR(script->pc);
        int *name2 = script->pc;
        Actor *a1 = Actor_FindByName((const char *)name1);
        Actor *a2 = Actor_FindByName((const char *)name2);
        if (a1 && a2) {
            V3 v;
            v.x = ((float *)Actor_BackupPos(a2))[0] + x;
            v.y = ((float *)Actor_BackupPos(a2))[1] + y;
            v.z = ((float *)Actor_BackupPos(a2))[2] + z;
            Actor_SetPosVec(a1, &v);
            V3 rr(0.0f, r * 0.017453292f, 0.0f);
            Actor_SetRotationVec(a1, &rr);
        }
        SKIP_STR(script->pc);
        break;
    }
    case 128:
        CharaPack_SetBattleEnemyId(pc[1], pc[2]);
        script->pc += 3;
        break;
    case 129: {
        int *name = pc + 1;
        int n = strlen((const char *)name) + 1;
        script->pc = pc + ((n + 3) & ~3) / 4;
        int v = script->pc[1];
        script->pc += 2;
        Actor *act = Actor_FindByName((const char *)name);
        if (act)
            Chara_SetDeathTextures(act->textures, v);
        break;
    }
    case 130:
        CharaPack_SetScriptMarker(pc[1], pc[2]);
        script->pc += 3;
        break;
    case 131: {
        int kind = pc[1];
        int x = pc[2];
        int m = pc[3];
        int y = pc[4];
        int q = pc[5];
        script->pc = pc + 6;
        int id = Chara_FindIdByName((const char *)script->pc);
        if (!Actor_FindByKind(kind)) {
            int ok = 1;
            if (CharaId_IsServant(id) && g_Save.charaId != id)
                ok = 0;
            if (ok) {
                if (m == -1)
                    m = 1;
                if (q < 1) {
                    q = 1;
                }
                CharaPack_Spawn(1, kind, id, 4, x, CharaParam_FindIndex(id), 1, 0, m, 0, y, q, -1, 0, 0, 0, 0, 0, 1);
            }
        }
        SKIP_STR(script->pc);
        break;
    }
    case 132: {
        int kind = pc[1];
        script->pc = pc + 2;
        Actor *act = Actor_FindByKind(kind);
        if (!act)
            break;
        int id = act->id;
        int x = Actor_GetModelVariant(act);
        int y = Actor_GetVariant(act);
        Chara_ReleaseResources(act, 1);
        if (Actor_FindByIdVariant(id, x, y)) {
            break;
        }
        void *z = CharaData_FindExact(id, y, x);
        if (!z)
            break;
        CharaData_Free((CharacterData *)z);
        CharaPack_ReleaseByKind(kind);
        break;
    }
    case 133: {
        int *zname = pc + 1;
        int n = strlen((const char *)zname) + 1;
        int v;
        int aw;
        Actor *act;
        script->pc = pc + ((n + 3) & ~3) / 4;
        v = script->pc[1];
        aw = script->pc[2];
        script->pc = script->pc + 3;
        act = Actor_FindByName((const char *)zname);
        if (act) {
            int scriptEntry = act->scriptEntry;
            int a18 = act->group;
            int slot = act->kind;
            int aid = act->id;
            int a24 = act->linkId;
            int k = CharaParam_FindIndex(aid);
            int z = Chara_GetLevel(act);
            unsigned char b = act->async;
            V3 pos, rot;
            void *pp;
            int mode;
            Attach *ents[36];
            int cnt;
            int i;
            unsigned char e;
            int zbx;
            int by;
            void *y;
            int aev;
            Actor *na;
            Vec3_CopyIfSet(&pos, Actor_BackupPos(act));
            Vec3_CopyIfSet(&rot, Actor_GetRotation(act));
            mode = -1;
            pp = 0;
            cnt = 0;
            memset(ents, 0, sizeof(ents));
            for (i = 0; i < FieldEffect_CountByActor((const char *)zname); i++) {
                ents[cnt] = (Attach *)FieldEffect_GetByActor((const char *)zname, i);
                cnt++;
            }
            e = CharaPack_GetAltData(aid);
            zbx = Actor_GetModelVariant(act);
            by = Actor_GetVariant(act);
            Chara_ReleaseResources(act, 1);
            y = CharaData_Find(aid);
            if (y != 0)
                CharaData_Free((CharacterData *)y);
            int second = 1;
            int current = slot;
            if (slot == 0) {
                pp = g_Save.masterId;
                Var_Set(VAR_PLAYER_OUTFIT, v);
                mode = 0;
            } else if (current == second) {
                pp = g_Save.servantParam;
                Var_Set(VAR_SERVANT_COSTUME, v);
                mode = 1;
            } else if (slot == 2) {
                mode = 2;
            } else if (slot == 3) {
                mode = 3;
            } else if (slot > 3) {
                mode = 4;
            }
            if (aw < 1)
                aw = 1;
            else if (aw > 4)
                aw = 4;
            else
                aw = aw;
            void *event = (void *)Event_Get();
            aev = 0;
            if (event)
                aev = 1;
            CharaPack_ResetBySecondaryId(aid);
            CharaPack_Spawn(a18, slot, aid, mode, a24, k, 1, pp, z, 0, v, aw, -1, 0, 0, aev, 0, 0, b);
            na = Actor_FindByName((const char *)zname);
            if (na) {
                int j;
                void *evp;
                for (j = 0; j < cnt; j++)
                    ents[j]->owner = na;
                Actor_SetPosVec(na, &pos);
                Actor_SetRotationVec(na, &rot);
                Actor_SetScriptEntry(na, scriptEntry);
                evp = (void *)Event_Get();
                if (evp) {
                    if (e == 0)
                        Event_AddActorRestore((int)evp, aid, zbx, by);
                    Event_AttachMotions((Event *)evp, na);
                }
            }
        }
        break;
    }
    case 134: {
        Actor *a1;
        a1 = 0;
        Actor *a2;
        a2 = 0;
        a1 = Actor_FindByName(D_08A1DD78);
        a2 = Actor_FindByName(D_08A1DD80);
        int zaaaaaang;
        zaaaaaang = script->pc[1];
        if (a1 && a2) {
            V3 tmp, u, t, pos, rot, up;
            Mat4 m;
            V3 res;
            Vec3_CopyIfSet(&pos, Actor_BackupPos(a1));
            Vec3_CopyIfSet(&rot, Actor_GetRotation(a1));
            Vec3_Set((Vec3 *)&up, 0.0f, 0.0f, 1.0f);
            Vec3_Normalize((int)&up, (Vec3 *)&tmp);
            Mat4_Identity(&m);
            Mat4_RotateY(&m, rot.y);
            Mat4_RotateY(&m, (float)zaaaaaang * 3.1415927f / 180.0f);
            Vec3_Transform((Vec3 *)&up, &m, (Vec3 *)&up);
            float distance = 0.84f;
            V3 *result = &res;
            Vec3_Scale((int)&up, (Vec3 *)&t, -1.0f);
            Vec3_Scale((int)&t, (Vec3 *)&u, distance);
            Vec3_Add((int)&pos, (Vec3 *)result, &u);
            Actor_SetPosVec(a2, result);
            Actor_SetRotationVec(a2, &rot);
        }
        script->pc = script->pc + 2;
        break;
    }
    case 135:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        script->pc = Script_ReadOperand(script, script->pc, &c);
        Player_SetCostume(*a, *b, *c);
        break;
    case 136:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Player_SetColors(*a, *b);
        break;
    case 137: {
        int zzzfld;
        script->pc = Script_ReadOpOperand(script, pc, &a);
        int ol33808;
        ol33808 = 0;
        int aol84733;
        int ol17241 = *a;
        ol33808 = ol17241;
        aol84733 = ol33808;
        zzzfld = aol84733;
        int zzzaid;
        zzzaid = g_Save.charaId;
        if (zzzaid != -1) {
            Actor *x;
            x = (Actor *)Actor_FindById(zzzaid);
            if (x) {
                Pos3W *pk_tmp;
                pk_tmp = 0;
                Pos3W tmp;
                Vec3_CopyIfSet((V3 *)&tmp, Actor_BackupPos(x));
                pk_tmp = &tmp;
                s_v0 = tmp;
                Vec3_CopyIfSet((V3 *)&tmp, Actor_GetRotation(x));
                s_v1 = tmp;
                Model_DeleteTextures(&x->model);
                Chara_ReleaseResources(x, 1);
            }
            void *y;
            y = CharaData_Find(zzzaid);
            if (y) {
                CharaData_Free((CharacterData *)y);
            }
            CharaPack_ReleaseByCharaId(zzzaid);
        }
        void *q;
        q = (void *)MyRoom_Get();
        if (0 != q) {
            MyRoom_FreeTexBank((MyRoom *)q);
        }
        Field_ReleaseMapResources();
        Field_ReleaseSubMapPak();
        Field_RequestSubMapPak((int)BgField_GetId(), -1, zzzfld);
        Event_RefreshCurrentPaks(zzzfld);
        break;
    }
    case 138:
        if (!Field_IsSubMapPakReady())
            return 0;
        if (!Event_IsCurrentNotLoading())
            return 0;
        script->pc += 1;
        break;
    case 139: {
        int id;
        id = 0;
        Field_LoadMapTextures((int)BgField_GetId());
        id = g_Save.charaId;
        int zk;
        int slot;
        slot = 0;
        zk = CharaParam_FindIndex(id);
        slot = 1;
        int mode = -1;
        int second = g_Save.servantCostume;
        CharaPack_Spawn(0, slot, id, 1, -1, zk, 1, g_Save.servantParam, 1, 1, second, 1, mode, 0, 0, 0, 0, 0, 0);
        CharaPack_SetPosition(slot, (V3 *)&s_v0);
        CharaPack_SetRotation(slot, (V3 *)&s_v1);
        void *q;
        q = (void *)MyRoom_Get();
        if (q != 0)
            MyRoom_LoadAssets((MyRoom *)q);
        script->pc += 1;
        break;
    }
    case 140: {
        int *next = Script_ReadOpOperand(script, pc, &a);
        int *arg = a;
        script->pc = next;
        int enabled = *arg;
        if (enabled) {
            Actor *x;
            x = (Actor *)Actor_FindById(g_Save.playerId);
            if (!x) {
                break;
            }
            if (x->id != 1) {
                break;
            }
            D_08B2964C = x->costumeTextures.part2;
            int aap;
            aap = Actor_GetCostumePart0(x);
            Player_SetCostume(aap, Actor_GetFemaleCostumePart1(x), 5);
        } else {
            Actor *x;
            x = (Actor *)Actor_FindById(g_Save.playerId);
            if (0 == x) {
                break;
            }
            if (x->id != 1) {
                break;
            }
            if (Actor_GetCostumePart2(x) != 5) {
                break;
            }
            int aap;
            aap = Actor_GetCostumePart0(x);
            Player_SetCostume(aap, Actor_GetFemaleCostumePart1(x), D_08B2964C);
        }
        break;
    }
    case 142:
        ActorMgr_MakeGray();
        script->pc += 2;
        break;
    case 143:
        ActorMgr_MakeSepia();
        script->pc += 2;
        break;
    case 144:
        g_Save.chosenServantId = g_Save.charaId;
        g_Save.chosenServantCostume = g_Save.servantCostume;
        g_Save.charaId = 0x26;
        g_Save.servantCostume = -1;
        script->pc += 1;
        break;
    case 145:
        g_Save.charaId = g_Save.chosenServantId;
        g_Save.servantCostume = g_Save.chosenServantCostume;
        ServantParam_Copy(
            (ServantParam *)g_Save.servantParam, CharaParam_FindIndex(g_Save.charaId), g_Save.servantLevel);
        script->pc += 1;
        break;
    case 146: {
        float x = ((float *)pc)[1];
        float y = ((float *)pc)[2];
        float z = ((float *)pc)[3];
        Actor *act = Actor_FindByName((const char *)(pc + 4));
        if (act != 0) {
            V3 v;
            Vec3_Set((Vec3 *)&v, x, y, z);
            Actor_SetPosVec(act, &v);
        }
        script->pc += 4;
        SKIP_STR(script->pc);
        break;
    }
    case 147: {
        Actor *act = Actor_FindByName((const char *)(pc + 1));
        if (act && (act->flags & 0x40000000) && act->respawnEvent != -1) {
            act->respawnTime = 0;
            V3 tmp;
            V3 *pk_tmp = &tmp;
            Sound_PlaySeAt(0x3F, (int)(V3 *)Vec3_CopyIfSet(&tmp, (V3 *)&act->spawnPos.x), 5.0f, 24.0f, 1.0f, 0.0f);
            Actor_SetPosVec(act, (V3 *)&act->spawnPos.x);
            Actor_SetAiState(act, 0);
            ActorMgr_Link(act);
            act->flags &= ~0x40000080;
            Actor_StartOverlay(act, 10, 3, 0, -1);
            Actor_SetAction(act, ACTION_IDLE, 0);
            Chara_SetHp(act, Chara_GetMaxHp(act));
            Chara_SetMp(act, Chara_GetMaxMp(act));
            act->fadeStep = 5;
            act->safeTime = 0;
            act->flags |= 0x2000;
            act->motionSet->flags &= ~4;
        }
        script->pc += 1;
        SKIP_STR(script->pc);
        break;
    }
    case 148: {
        int v;
        v = pc[1];
        Actor *act;
        act = Actor_FindByName((const char *)(pc + 2));
        if (act)
            Actor_SetScriptEntry(act, v);
        script->pc += 2;
        SKIP_STR(script->pc);
        break;
    }
    case 149: {
        Actor *act = Actor_FindByName((const char *)(pc + 1));
        if (act)
            act->assetFlags = act->assetFlags | 1;
        script->pc += 1;
        SKIP_STR(script->pc);
        break;
    }
    case 150:
        CharaPack_RequestNew(pc[1], pc[2]);
        script->pc += 3;
        break;
    case 151: {
        int *name = pc + 1;
        Actor *act = Actor_FindByName((const char *)name);
        int *q = script->pc;
        int n = strlen((const char *)name) + 1;
        script->pc = q + ((n + 3) & ~3) / 4;
        float f = ((float *)script->pc)[1];
        script->pc += 2;
        if (act)
            Actor_SetDrawDistance(act, f);
        break;
    }
    case 152: {
        int *name;
        name = pc + 1;
        Actor *act = Actor_FindByName((const char *)name);
        Actor *self = act;
        int *q = script->pc;
        int n = strlen((const char *)name) + 1;
        int *p = q + ((n + 3) & ~3) / 4;
        script->pc = p;
        int x = p[1];
        int y = p[2];
        float f = ((float *)p)[3] * 2.0f;
        script->pc = p + 4;
        if (!self) {
            break;
        }
        self->motionSet->flags &= ~1;
        self->flags |= 8;
        self->motionSet->flags |= 4;
        Actor_PlayMotionOf(self, act, x, y, f);
        self->footprintDelay = 4;
        break;
    }
    case 153: {
        int *name = pc + 1;
        Actor *act = Actor_FindByName((const char *)name);
        Actor *self = act;
        int *q = script->pc;
        int n = strlen((const char *)name) + 1;
        int *p = q + ((n + 3) & ~3) / 4;
        script->pc = p;
        int x = p[1];
        int y = p[2];
        float f = ((float *)p)[3] * 2.0f;
        script->pc = p + 4;
        if (self == 0)
            break;
        self->motionSet->flags &= ~1;
        self->flags |= 8;
        self->motionSet->flags &= ~4;
        Actor_PlayMotionOf(self, act, x, y, f);
        self->motionSet->flags |= 4;
        self->footprintDelay = 4;
        break;
    }
    case 154: {
        int *name1 = pc + 1;
        Actor *act = Actor_FindByName((const char *)name1);
        int *q = script->pc;
        int n = strlen((const char *)name1) + 1;
        int *p = q + ((n + 3) & ~3) / 4;
        int *name2;
        name2 = p + 1;
        script->pc = p;
        int m = strlen((const char *)name2) + 1;
        script->pc = p + ((3 + m) & ~3) / 4;
        int v = script->pc[1];
        float f = ((float *)script->pc)[2];
        script->pc += 3;
        Mark *mk = (Mark *)FieldObj_FindByName((const char *)name2, v);
        if (act && mk)
            Actor_TurnTowardPosition(act, &mk->pos, f);
        break;
    }
    case 155: {
        int kind = pc[1];
        int v = pc[2];
        Actor *act = Actor_FindByKind(kind);
        if (act) {
            float sc = 1.0f;
            if (v > 0 && v < 2)
                sc = 0.5f;
            act->baseSpeedScale = sc;
        }
        script->pc += 3;
        break;
    }
    case 156: {
        int *name = pc + 1;
        Actor *act = Actor_FindByName((const char *)name);
        int *q = script->pc;
        int n = strlen((const char *)name) + 1;
        script->pc = q + ((n + 3) & ~3) / 4;
        float f = ((float *)script->pc)[1] * 0.017453292f;
        script->pc += 2;
        if (act) {
            V3 r;
            V3 *pk_r = &r;
            Vec3_CopyIfSet(&r, Actor_GetRotation(act));
            r.z = f;
            Actor_SetRotation(act, &r);
            Actor_SyncLookAt(act);
        }
        break;
    }
    case 157: {
        int v = pc[1];
        int *name = pc + 2;
        Actor *act = Actor_FindByName((const char *)name);
        if (act) {
            if (v) {
                act->flags = act->flags | 0x40;
            } else
                act->flags &= ~0x40;
        }
        int *p;
        p = script->pc + 2;
        script->pc = p;
        int n = strlen((const char *)name) + 1;
        script->pc = p + ((n + 3) & ~3) / 4;
        break;
    }
    case 158: {
        int kind = pc[1];
        if (Actor_FindByKind(kind)) {
            Chara_ReleaseResources(cur, 1);
            void *y = CharaData_Find(cur->id);
            if (0 != y)
                CharaData_Free((CharacterData *)y);
            CharaPack_ReleaseByKind(kind);
        }
        script->pc += 2;
        break;
    }
    case 159: {
        Actor *act = Actor_FindByName(D_08A1DD88);
        if (act != 0) {
            int id = act->id;
            CharaPack_SaveTransformById(act->kind);
            Chara_ReleaseResources(act, 1);
            void *y = CharaData_Find(id);
            if (y != 0)
                CharaData_Free((CharacterData *)y);
            CharaPack_UnloadByCharaId(id);
        }
        script->pc += 1;
        break;
    }
    case 160: {
        Actor *act = Actor_FindByName(D_08A1DD90);
        if (act) {
            int id = act->id;
            CharaPack_SaveTransformById(act->kind);
            Chara_ReleaseResources(act, 1);
            void *y = CharaData_Find(id);
            if (y) {
                CharaData_Free((CharacterData *)y);
            }
            CharaPack_UnloadByCharaId(id);
        }
        script->pc += 1;
        break;
    }
    case 161: {
        int *name = pc + 1;
        Actor *act = Actor_FindByName((const char *)name);
        int *p = script->pc;
        int n = strlen((const char *)name) + 1;
        p += ((n + 3) & ~3) / 4;
        script->pc = p;
        float x = ((float *)p)[1];
        float y = ((float *)p)[2];
        float z = ((float *)p)[3];
        int i1 = p[4];
        int i2 = p[5];
        script->pc = p + 6;
        if (act)
            Actor_SetLookAtAngles(act, i1, i2, x, y, z);
        break;
    }
    case 162: {
        int value = pc[1];
        script->pc = pc + 2;
        g_ScriptContext.spawnVariant = value;
    } break;
    case 163: {
        int *name = pc + 1;
        Actor *actor = Actor_FindByName((const char *)name);
        int *p;
        p = script->pc;
        int n = strlen((const char *)name) + 1;
        p += ((n + 3) & ~3) / 4;
        script->pc = p;
        int enable = script->pc[1];
        if (actor) {
            if (!enable) {
                actor->flags &= ~0x1000;
                actor->flags &= ~0x4000000;
            } else {
                actor->flags |= 0x1000;
                actor->flags |= 0x4000000;
            }
        }
        script->pc += 2;
        break;
    }
    case 164:
        if (D_08A2A248 != -1)
            CharaPack_ReloadByName(Chara_GetSlot(D_08A2A248));
        script->pc += 1;
        break;
    case 165:
        if (D_08A2A24C != -1)
            CharaPack_ReloadByName(Chara_GetSlot(D_08A2A24C));
        script->pc += 1;
        break;
    case 166: {
        int *name = pc + 1;
        Actor *act = Actor_FindByName((const char *)name);
        if (act) {
            int id = act->id;
            Chara_ReleaseResources(act, 1);
            void *y = CharaData_Find(id);
            if (y) {
                CharaData_Free((CharacterData *)y);
            }
            CharaPack_UnloadByCharaId(id);
        }
        int *q = script->pc;
        int n = strlen((const char *)name) + 1;
        script->pc = q + ((n + 3) & ~3) / 4;
        script->pc += 1;
        break;
    }
    case 167: {
        int *name = pc + 1;
        CharaPack_ReloadByName(name);
        int *q = script->pc;
        int n = strlen((const char *)name) + 1;
        script->pc = q + ((n + 3) & ~3) / 4;
        script->pc += 1;
        break;
    }
    case 168: {
        int *name = pc + 1;
        Actor *actor = Actor_FindByName((const char *)name);
        if (actor) {
            if (!Actor_IsLookAtDone(actor))
                return 0;
            int *p = script->pc;
            int n = strlen((const char *)name) + 1;
            script->pc = p + ((n + 3) & ~3) / 4;
            script->pc++;
        } else {
            int *p = script->pc;
            int n = strlen((const char *)name) + 1;
            script->pc = p + ((n + 3) & ~3) / 4;
            script->pc++;
        }
        break;
    }
    case 169: {
        int value = pc[1];
        int *first = 0;
        int *p = pc + 1;
        first = p + 1;
        script->pc = p;
        int n = strlen((const char *)first) + 1;
        p += ((n + 3) & ~3) / 4;
        script->pc = p;
        p = script->pc + 1;
        script->pc = p;
        Actor *actor = Actor_FindByName((const char *)p);
        if (actor)
            Actor_ShowShape(actor, (const char *)first, value);
        int *end = script->pc;
        int length = strlen((const char *)p) + 1;
        script->pc = end + ((length + 3) & ~3) / 4;
        break;
    }
    case 170: {
        int *name = pc + 1;
        Actor *actor = Actor_FindByName((const char *)name);
        int *p = script->pc;
        int n = strlen((const char *)name) + 1;
        p += ((n + 3) & ~3) / 4;
        script->pc = p;
        int pct = script->pc[1];
        if (pct > 100)
            pct = 100;
        if (pct < -1)
            pct = 0;
        if (actor && pct > 0) {
            int hp = Chara_GetMp(actor);
            pct = (int)((float)Chara_GetMaxMp(actor) / 100.0f * (float)pct);
            if (pct < 1)
                pct = 1;
            hp -= pct;
            if (hp < 1)
                hp = 1;
            Chara_SetMp(actor, hp);
        }
        script->pc += 2;
        break;
    }
    case 171:
        ActorMgr_ResetLookAt();
        script->pc += 1;
        break;
    case 172:
        ActorMgr_ResetLookAt();
        script->pc += 1;
        break;
    case 173:
        ActorMgr_SyncLookAt();
        script->pc += 1;
        break;
    case 174: {
        int i;
        for (i = 0; i < 4; i++) {
            AList *l = &g_ActorMgr.lists[i];
            ANode *n;
            for (n = (ANode *)ListLink_GetNext(l); n != (ANode *)l; n = (ANode *)ListLink_GetNext(n)) {
                Actor *act = n->actor;
                if (act) {
                    act->flags |= 8;
                    act->motionSet->flags |= 1;
                    act->motionSet->flags &= ~4;
                    Actor_PlayMotionOf(act, act, -1, act->motionMode, 0.0f);
                    act->motionSet->flags |= 4;
                    act->footprintDelay = 4;
                }
            }
        }
        script->pc += 1;
        break;
    }
    case 175: {
        int *name = pc + 1;
        Actor *actor = Actor_FindByName((const char *)name);
        int *p;
        p = script->pc;
        int n = strlen((const char *)name) + 1;
        p += ((n + 3) & ~3) / 4;
        script->pc = p;
        if (actor) {
            if (!(actor->flags & 0x20))
                script->pc = (int *)Script_GetCodeAddr(script, script->pc[1]);
            else
                script->pc = script->pc + 2;
        } else {
            script->pc = script->pc + 2;
        }
        break;
    }
    case 176: {
        int *name = pc + 1;
        Actor *actor = Actor_FindByName((const char *)name);
        int *p;
        p = script->pc;
        int n = strlen((const char *)name) + 1;
        p += ((n + 3) & ~3) / 4;
        script->pc = p;
        if (actor) {
            if ((actor->flags & 0x20) != 0)
                script->pc = (int *)Script_GetCodeAddr(script, script->pc[1]);
            else
                script->pc = script->pc + 2;
        } else {
            script->pc = script->pc + 2;
        }
        break;
    }
    case 177: {
        Actor *x;
        x = (Actor *)Actor_FindById(g_Save.playerId);
        if (x && x->action == ACTION_PLAYER_BUTTON) {
            return 0;
        }
        script->pc = script->pc + 1;
        break;
    }
    case 178: {
        int r = 0;
        Actor *x = (Actor *)Actor_FindById(g_Save.playerId);
        if (x && x->action == ACTION_PLAYER_BUTTON)
            r = 1;
        script->res = (int)r;
        script->res2 = (int)r;
        script->pc += 1;
        break;
    }
    case 179: {
        int i;
        i = 0;
        for (i = 0; i < 4; i++) {
            AList *l;
            l = &g_ActorMgr.lists[i];
            ANode *n;
            n = 0;
            for (n = (ANode *)ListLink_GetNext(l); n != (ANode *)l; n = (ANode *)ListLink_GetNext(n)) {
                Actor *act = n->actor;
                if (act && CharaId_IsEnemy(act->id))
                    act->stateFlags |= 0x10000000;
            }
        }
        script->pc += 1;
        break;
    }
    case 180: {
        int i;
        i = 0;
        for (i = 0; i < 4; i++) {
            AList *l = &g_ActorMgr.lists[i];
            ANode *n;
            for (n = (ANode *)ListLink_GetNext(l); n != (ANode *)l; n = (ANode *)ListLink_GetNext(n)) {
                Actor *act = n->actor;
                if (act && CharaId_IsEnemy(act->id)) {
                    act->stateFlags &= ~0x10000000;
                }
            }
        }
        script->pc += 1;
        break;
    }
    case 181: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act)
            Actor_SelectAnkle(act, *a);
        SKIP_STR(script->pc);
        break;
    }
    case 182: {
        script->pc = Script_ReadOpOperand(script, pc, &a);
        Actor *act = Actor_FindByName((const char *)script->pc);
        if (act != 0)
            Actor_ShowCheek(act, *a);
        SKIP_STR(script->pc);
        break;
    }
    case 183: {
        int *name = pc + 1;
        int n = strlen((const char *)name) + 1;
        script->pc = pc + ((n + 3) & ~3) / 4;
        int v = script->pc[1];
        Actor *act = Actor_FindByName((const char *)name);
        if (act) {
            if (v)
                act->assetFlags |= 4;
            else
                act->assetFlags &= ~4;
        }
        script->pc += 2;
        break;
    }
    case 184:
        script->pc = Script_ReadOpOperands2(script, pc, &a, &b);
        Player_SetAccessoryFlags(*a, *b);
        break;
    }
    return script->pc;
}
