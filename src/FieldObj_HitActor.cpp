#include "game/actor_funcs.h"
#include "game/field_obj.h"

extern "C" {
extern const char D_089BDBCC[1];
extern int g_Camera;
int CharaId_IsEnemy(int);
char *strstr(const char *, const char *);
void DungeonDamage_Show(void *, int, int, int, int);
void Chara_AddMpRatio(Actor *, float);
void Chara_AddHpRatio(Actor *, float);
int Chara_GetMaxMp(Actor *);
int Chara_GetMaxHp(Actor *);
void FieldTrap_ShowBlast(Actor *);
void FieldTrap_ShowHit(Actor *);
void GameCamera_StartShakeEx(int, float, int, int, float, float, float, float, float);
int Chara_GetLevel(Actor *);
int FieldStatus_GetFlags(void);
void FieldTrap_SpawnStan(Actor *);
int Chara_GetHp(Actor *);
void Chara_SetHp(Actor *, int);
void FieldObj_HitActor(FieldObj *b, Actor *a);

void FieldObj_HitActor(FieldObj *fieldObj, Actor *a)
{
    int st = 0, fl = 0;
    if (((int)a->flags) & 0x10000)
        return;
    if (Actor_HasHitId(a, fieldObj->serial))
        return;
    if (a->kind && !CharaId_IsEnemy(a->id))
        return;
    if (strstr(a->name, D_089BDBCC))
        return;
    if ((fieldObj->flags & 0x400000) && a->group)
        return;
    if (!(fieldObj->flags & 0x4000000)) {
        if (!Actor_IsTargetable(a, 1))
            return;
        if (a->id == 0x72)
            return;
    }
    if (fieldObj->effectKind != -1) {
        int d = Actor_ApplyHpMpEffect(a, fieldObj->effectKind, fieldObj->effectAmount, fieldObj->effectParam);
        DungeonDamage_Show(((char *)&a->position), d, -1, 0, 0);
        if ((((int)a->flags) & 0x4000) && a->partner) {
            d = Actor_ApplyHpMpEffect(a->partner, fieldObj->effectKind, fieldObj->effectAmount, fieldObj->effectParam);
            DungeonDamage_Show(((char *)&a->partner->position), d, -1, 0, 0);
        }
    }
    switch (fieldObj->effectKind) {
    case -1:
        if (((Actor *)fieldObj->actor)) {
            if (!Actor_RollPartnerGuard(a)) {
                if (!a->kind) {
                    Chara_AddMpRatio(a, -0.13f);
                    DungeonDamage_Show(((char *)&a->position), (int)(Chara_GetMaxMp(a) * -0.13f), -1, 0, 0);
                    if (a->partner) {
                        Chara_AddHpRatio(a->partner, -0.13f);
                        DungeonDamage_Show(
                            ((char *)&a->partner->position), (int)(Chara_GetMaxHp(a->partner) * -0.13f), -1, 0, 0);
                        Chara_AddMpRatio(a->partner, -0.13f);
                    }
                }
                FieldTrap_ShowBlast(a);
                st = 9;
                fl = 0x20;
            } else {
                Actor_SwapWithPartner(((char *)&fieldObj->position), ((char *)&((Actor *)fieldObj->actor)->position), a);
                FieldTrap_ShowHit(a);
                fl = 0x8000;
            }
            ActorMgr_RequestHidden(0, 0xF, 0);
        }
        break;
    case 0x1D:
        st = 1;
        fl = 0x20;
        switch (fieldObj->hitKind) {
        case 0:
            st = 0x11;
            break;
        case 1:
            st = 0x21;
            break;
        }
        a->autoBattleTimer -= 2;
        break;
    }
    if (fl) {
        if (!(fl & 0x8000)) {
            if (((int)a->flags) & 0x14000) {
                a->blinkTime = 0x96;
                if ((((int)a->flags) & 0x4000) && a->partner)
                    a->partner->blinkTime = 0x96;
            }
            if (((int)a->stateFlags) & 0x30000) {
                if (((int)a->flags) & 0x10000) {
                    if (a->leader)
                        a->leader->aiEvents |= 0x200;
                } else {
                    a->aiEvents |= 0x200;
                }
            }
        }
        if (fieldObj->flags & 0x400000) {
            GameCamera_StartShakeEx(g_Camera, 0.0f, 4, 0x1E, 1.25f, 0.75f, 0.75f, 100.0f, 100.0f);
        } else if (a->kind) {
            Actor *p = Actor_FindByKind(0);
            if (p) {
                if (Chara_GetLevel(p) - Chara_GetLevel(a) >= 5) {
                    if (!(*((int *)a->settings) & 0x8000)) {
                        a->flags |= 0x80;
                        Actor_SetAction(a, 17, 0);
                    }
                    goto end;
                } else if (((Actor *)fieldObj->actor) && !((Actor *)fieldObj->actor)->group && (FieldStatus_GetFlags() & 0x80)) {
                    a->safeTime = 0xE1;
                    st |= 0x40;
                    FieldTrap_SpawnStan(a);
                } else {
                    a->safeTime = 0x96;
                    FieldTrap_SpawnStan(a);
                }
                if ((((int)a->flags) & 0x4000) && a->partner) {
                    a->partner->safeTime = a->safeTime;
                    FieldTrap_SpawnStan(a->partner);
                }
            }
        }
    end:
        a->stateFlags |= fl;
        a->reactions = st;
        if ((((int)a->flags) & 0x4000) && a->partner) {
            a->partner->stateFlags |= fl;
            a->partner->reactions = st;
        }
        if ((((int)a->flags) & 0x4000) && a->partner && Chara_GetHp(a->partner) <= 0)
            Chara_SetHp(a->partner, 1);
    }
    if (fieldObj->flags & 0x4000000)
        a->aiEvents |= 0x80;
    else if (fieldObj->flags & 0x400000)
        a->aiEvents |= 0x40;
    fieldObj->flags |= 0x200;
    Actor_AddHitId(a, fieldObj->serial);
}
}
