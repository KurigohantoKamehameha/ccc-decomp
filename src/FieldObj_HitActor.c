#include "game/actor.h"
#include "game/field_obj.h"

typedef struct Actor Actor;

extern const char D_089BDBCC[1]; extern int g_Camera;
int Actor_HasHitId(Actor *, int); void Actor_AddHitId(Actor *, int); int CharaId_IsEnemy(int); char *strstr(const char *, const char *); int Actor_IsTargetable(Actor *, int); int Actor_ApplyHpMpEffect(Actor *, int, int, int); void DungeonDamage_Show(void *, int, int, int, int); int Actor_RollPartnerGuard(Actor *); void Chara_AddMpRatio(Actor *, float); void Chara_AddHpRatio(Actor *, float); int Chara_GetMaxMp(Actor *); int Chara_GetMaxHp(Actor *); void FieldTrap_ShowBlast(Actor *); void Actor_SwapWithPartner(void *, void *, Actor *); void FieldTrap_ShowHit(Actor *); void ActorMgr_RequestHidden(int, int, int); void GameCamera_StartShakeEx(int, float, int, int, float, float, float, float, float); Actor *Actor_FindByKind(int); int Chara_GetLevel(Actor *); void Actor_SetAction(Actor *, int, int); int FieldStatus_GetFlags(void); void FieldTrap_SpawnStan(Actor *); int Chara_GetHp(Actor *); void Chara_SetHp(Actor *, int);
void FieldObj_HitActor(FieldObj *b, Actor *a);
void FieldObj_HitActor(FieldObj *b, Actor *a)
{
    int st = 0, fl = 0;
    if (((int)a->flags) & 0x10000) return;
    if (Actor_HasHitId(a, b->serial)) return;
    if (a->kind && !CharaId_IsEnemy(a->id)) return;
    if (strstr(a->name, D_089BDBCC)) return;
    if ((b->flags & 0x400000) && a->group) return;
    if (!(b->flags & 0x4000000)) {
        if (!Actor_IsTargetable(a, 1)) return;
        if (a->id == 0x72) return;
    }
    if (b->effectKind != -1) {
        int d = Actor_ApplyHpMpEffect(a, b->effectKind, b->effectAmount, b->effectParam);
        DungeonDamage_Show(((char *)&a->position), d, -1, 0, 0);
        if ((((int)a->flags) & 0x4000) && a->partner) { d = Actor_ApplyHpMpEffect(a->partner, b->effectKind, b->effectAmount, b->effectParam); DungeonDamage_Show(((char *)&a->partner->position), d, -1, 0, 0); }
    }
    switch (b->effectKind) {
        case -1:
        if (((Actor *)b->actor)) {
            if (!Actor_RollPartnerGuard(a)) {
                if (!a->kind) {
                    Chara_AddMpRatio(a, -0.13f);
                    DungeonDamage_Show(((char *)&a->position), (int)(Chara_GetMaxMp(a) * -0.13f), -1, 0, 0);
                    if (a->partner) {
                        Chara_AddHpRatio(a->partner, -0.13f);
                        DungeonDamage_Show(((char *)&a->partner->position), (int)(Chara_GetMaxHp(a->partner) * -0.13f), -1, 0, 0);
                        Chara_AddMpRatio(a->partner, -0.13f);
                    }
                }
                FieldTrap_ShowBlast(a);
                st = 9;
                fl = 0x20;
            } else {
                Actor_SwapWithPartner(((char *)&b->position), ((char *)&((Actor *)b->actor)->position), a);
                FieldTrap_ShowHit(a);
                fl = 0x8000;
            }
            ActorMgr_RequestHidden(0, 0xF, 0);
        }
        break;
        case 0x1D:
        st = 1;
        fl = 0x20;
        switch (b->hitKind) {
            case 0: st = 0x11; break;
            case 1: st = 0x21; break;
        }
        a->autoBattleTimer -= 2;
        break;
    }
    if (fl) {
        if (!(fl & 0x8000)) {
            if (((int)a->flags) & 0x14000) {
                a->blinkTime = 0x96;
                if ((((int)a->flags) & 0x4000) && a->partner) a->partner->blinkTime = 0x96;
            }
            if (((int)a->stateFlags) & 0x30000) {
                if (((int)a->flags) & 0x10000) {
                    if (a->leader) a->leader->aiEvents |= 0x200;
                } else {
                    a->aiEvents |= 0x200;
                }
            }
        }
        if (b->flags & 0x400000) {
            GameCamera_StartShakeEx(g_Camera, 0.0f, 4, 0x1E, 1.25f, 0.75f, 0.75f, 100.0f, 100.0f);
        } else if (a->kind) {
            Actor *p = Actor_FindByKind(0);
            if (p) {
                if (Chara_GetLevel(p) - Chara_GetLevel(a) >= 5) {
                    if (!(*((int *)a->settings) & 0x8000)) {
                        a->flags |= 0x80;
                        Actor_SetAction(a, 0x11, 0);
                    }
                    goto end;
                } else if (((Actor *)b->actor) && !((Actor *)b->actor)->group && (FieldStatus_GetFlags() & 0x80)) {
                    a->safeTime = 0xE1;
                    st |= 0x40;
                    FieldTrap_SpawnStan(a);
                } else {
                    a->safeTime = 0x96;
                    FieldTrap_SpawnStan(a);
                }
                if ((((int)a->flags) & 0x4000) && a->partner) { a->partner->safeTime = a->safeTime; FieldTrap_SpawnStan(a->partner); }
            }
        }
        end:
        a->stateFlags |= fl;
        a->reactions = st;
        if ((((int)a->flags) & 0x4000) && a->partner) {
            a->partner->stateFlags |= fl;
            a->partner->reactions = st;
        }
        if ((((int)a->flags) & 0x4000) && a->partner && Chara_GetHp(a->partner) <= 0) Chara_SetHp(a->partner, 1);
    }
    if (b->flags & 0x4000000) a->aiEvents |= 0x80;
    else if (b->flags & 0x400000) a->aiEvents |= 0x40;
    b->flags |= 0x200;
    Actor_AddHitId(a, b->serial);
}
