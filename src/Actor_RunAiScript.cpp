#include "game/actor_funcs.h"
#include "game/save.h"
#include "game/rng.h"
#include "game/dungeon_hud_funcs.h"
#include "game/field_funcs.h"
#include "game/field_obj_funcs.h"
#include "game/field_scene_funcs.h"
#include "game/flag_funcs.h"
#include "game/chara_ids.h"
#include "game/story_flags.h"

inline Actor *Foe(Actor *s)
{
    return Actor_FindByKind((s->group ^ 1) * 2);
}

void Actor_RunAiScript(Actor *actor, int *prog, int hold)
{
    int done = 0;
    for (; *prog != -1; prog++) {
        int *p = (int *)((int)actor->script.base + *prog);
        int run = 1;
        while (run) {
            Actor *subject = actor;
            switch ((unsigned)*p) {
            case 0: {
                int n = p[1];
                if (n >= 200) {
                    subject = Foe(actor);
                    n -= 200;
                }
                run = Actor_CheckAiCondition(subject, n, p[2]);
                p += 3;
                break;
            }
            case 1:
                switch (p[1]) {
                case 0:
                    switch (p[2]) {
                    case 0:
                    case 16:
                        if (ActorMgr_CountEnemies()) {
                            actor->aiGoal = p[2];
                            done = 1;
                        } else
                            run = 0;
                        break;
                    case 1:
                        if (FieldObj_CountByFlags(0x1000, 0x10020)) {
                            actor->aiGoal = p[2];
                            done = 1;
                        } else
                            run = 0;
                        break;
                    case 2:
                    case 3:
                    case 4:
                    case 5:
                    case 6:
                    case 7:
                        if (Actor_IsTargetable(Foe(actor), 0)) {
                            actor->aiGoal = p[2];
                            done = 1;
                        } else
                            run = 0;
                        break;
                    case 8:
                    case 9:
                    case 10:
                    case 11:
                    case 12:
                    case 13:
                    case 14:
                    case 15:
                        actor->aiGoal = p[2];
                        done = 1;
                        break;
                    case -1: {
                        Actor *subject = Foe(actor);
                        int k = 0;
                        if (!Actor_CheckAiCondition(subject, 0x23, 0)) {
                            k = 1;
                            if (!Actor_CheckAiCondition(subject, 0x28, 0))
                                k = Actor_IsTargetable(subject, 0) ? 2 : -1;
                        }
                        actor->aiGoal = k;
                        done = 1;
                        break;
                    }
                    }
                    break;
                case 1:
                    if (p[3] == 0 && actor->pendingTrigger == -1) {
                        actor->pendingTrigger = p[2];
                        done = 1;
                        p[3] = 1;
                    } else
                        run = 0;
                    break;
                }
                p += 4;
                break;
            case 3:
                run = 0;
                break;
            case 4:
                Flag_Set(p[1], p[2]);
                p += 3;
                break;
            case 8: {
                int n = p[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF)) {
                    int *m = p + 2;
                    Rng r;
                    int k = r.Next() % n;
                    if (m[k * 4] != -1) {
                        int txt = (m + 3)[k * 4];
                        int *q = (int *)((int)actor->script.base + txt);
                        DungeonHud_PushLog(
                            (m + 0)[k * 4], (int)actor->script.base + (m + 1)[k * 4], *q, (m + 2)[k * 4], 0);
                    }
                }
                p += n * 4 + 2;
                break;
            }
            case 9: {
                int n = p[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF) && !p[2]) {
                    int *m = p + 3;
                    Rng r;
                    int k = r.Next() % n;
                    if (m[k * 4] != -1) {
                        int txt = (m + 3)[k * 4];
                        int *q = (int *)((int)actor->script.base + txt);
                        DungeonHud_PushLog(
                            (m + 0)[k * 4], (int)actor->script.base + (m + 1)[k * 4], *q, (m + 2)[k * 4], 0);
                    }
                    p[2] = 1;
                }
                p += n * 4 + 3;
                break;
            }
            case 10:
                DungeonHud_ClearLog();
                p++;
                break;
            case 11:
                actor->aiTimer = p[1];
                p += 2;
                break;
            case 12: {
                int lo = p[1];
                Rng r;
                actor->aiRandomTimer = lo + r.Next() % (p[2] - p[1]);
                p += 3;
                break;
            }
            case 13: {
                int n = p[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF)) {
                    int *m = p + 2;
                    Rng r;
                    int k = r.Next() % n;
                    if (m[k * 8] != -1) {
                        {
                            int txt = (m + 3)[k * 8];
                            int *q = (int *)((int)actor->script.base + txt);
                            DungeonHud_PushLog(
                                (m + 0)[k * 8], (int)actor->script.base + (m + 1)[k * 8], *q, (m + 2)[k * 8], 0);
                        }
                        if ((m + 4)[k * 8] != -1) {
                            int txt = (m + 7)[k * 8];
                            int *q = (int *)((int)actor->script.base + txt);
                            DungeonHud_PushLog(
                                (m + 4)[k * 8], (int)actor->script.base + (m + 5)[k * 8], *q, (m + 6)[k * 8], 0);
                        }
                    }
                }
                p += n * 8 + 2;
                break;
            }
            case 14: {
                int *m = p + 2;
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF) && !p[1]) {
                    int k = 0;
                    switch (g_Save.servantId) {
                    case CHARA_SABER:
                        k = 0;
                        break;
                    case CHARA_ARCHER:
                        k = 1;
                        break;
                    case CHARA_CASTER:
                        k = 2;
                        break;
                    default:
                        k = 0;
                        break;
                    }
                    if (m[k * 4] != -1) {
                        int txt = (m + 3)[k * 4];
                        int *q = (int *)((int)actor->script.base + txt);
                        DungeonHud_PushLog(
                            (m + 0)[k * 4], (int)actor->script.base + (m + 1)[k * 4], *q, (m + 2)[k * 4], 0);
                    }
                    p[1] = 1;
                }
                p += 14;
                break;
            }
            case 15: {
                int *m = p + 1;
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF)) {
                    int k = 0;
                    switch (g_Save.servantId) {
                    case CHARA_SABER:
                        k = 0;
                        break;
                    case CHARA_ARCHER:
                        k = 1;
                        break;
                    case CHARA_CASTER:
                        k = 2;
                        break;
                    case CHARA_GILGAMESH:
                        k = 3;
                        break;
                    default:
                        k = 0;
                        break;
                    }
                    if (m[k * 4] != -1) {
                        int txt = (m + 3)[k * 4];
                        int *q = (int *)((int)actor->script.base + txt);
                        DungeonHud_PushLog(
                            (m + 0)[k * 4], (int)actor->script.base + (m + 1)[k * 4], *q, (m + 2)[k * 4], 0);
                    }
                }
                p += 13;
                break;
            }
            case 16: {
                int n = p[1];
                if (n >= 200) {
                    subject = Foe(actor);
                    n -= 200;
                }
                run = 1;
                if (Actor_CheckAiCondition(subject, n, p[2])) {
                    int o = p[3];
                    p = (int *)((int)actor->script.base + o);
                } else
                    p += 4;
                break;
            }
            case 17: {
                int n = p[1], v = p[2], cnt = p[3], once = p[4];
                if (n >= 200) {
                    subject = Foe(actor);
                    n -= 200;
                }
                run = Actor_CheckAiCondition(subject, n, v);
                if (run && !Flag_Get(FLAG_AI_MOTIONS_OFF) && !once) {
                    int *m = p + 5;
                    Rng r;
                    int k = r.Next() % cnt;
                    if (m[k * 4] != -1) {
                        int txt = (m + 3)[k * 4];
                        int *q = (int *)((int)actor->script.base + txt);
                        DungeonHud_PushLog(
                            (m + 0)[k * 4], (int)actor->script.base + (m + 1)[k * 4], *q, (m + 2)[k * 4], 0);
                    }
                    p[4] = 1;
                }
                p += cnt * 4 + 5;
                break;
            }
            case 18: {
                int f = Field_Get();
                if (f)
                    FieldScene_RunSubScript((FieldScene *)f);
                p++;
                break;
            }
            case 19: {
                int n = p[1];
                if (!Flag_Get(FLAG_AI_MOTIONS_OFF) && !p[2]) {
                    int *m = p + 3;
                    for (int i = 0; i < n; i++)
                        if (m[i * 4] != -1) {
                            int txt = (m + 3)[i * 4];
                            int *q = (int *)((int)actor->script.base + txt);
                            DungeonHud_PushLog(
                                (m + 0)[i * 4], (int)actor->script.base + (m + 1)[i * 4], *q, (m + 2)[i * 4], 0);
                        }
                    p[2] = 1;
                }
                p += n * 4 + 3;
                break;
            }
            case 20:
                if (p[1] == 0 && p[2] == 3 && p[3] == 0) {
                    if (Actor_IsTargetable(Foe(actor), 0)) {
                        actor->aiGoal = 3;
                        p[3] = 1;
                    } else
                        run = 0;
                }
                p += 4;
                break;
            case 21:
                actor->aiGoal = p[1];
                p += 2;
                break;
            }
        }
        if (done)
            break;
    }
    if (!hold)
        actor->aiEvents &= ~8;
}
