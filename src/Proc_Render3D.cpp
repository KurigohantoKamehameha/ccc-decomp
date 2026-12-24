#include "game/vec.h"
#include "game/actor.h"
#include "game/save.h"

struct ActorClass { char pad[0x1C04]; virtual void v0(); virtual void Draw(); };
struct Cmd { int op; void *fn; void *arg; };
struct Ge { Cmd *cur; };
extern "C" {
extern Actor g_ActorMgr[4];
extern Ge *g_RenderQueue;
int CharaRes_AllReady(void); int BgField_GetShadowCollision(void); void RenderQueue_Select(int);
void ActorMgr_BeginShadows(void *); void Actor_DrawShadow(void *); void ActorMgr_EndShadows(void *);
int FieldStatus_GetFlags(void); int Event_IsActive(void); void Actor_ApplyOverlay(Actor *); void Actor_UpdateLightTint(Actor *); void Actor_EndOverlay(Actor *);
int Chara_GetHp(Actor *); int Chara_GetMaxHp(Actor *); int Chara_GetMp(Actor *); int Chara_GetMaxMp(Actor *); int Chara_GetLevel(Actor *);
void DungeonHud_DrawNumberAt(Vec4 *, float, int, int, int, int, int, int);
void BgField_RunAnimatedPass(void); void FieldObj_DrawFirst(void); void FieldObj_DrawNormal(void); void BgField_RunOpaquePass(void); void FieldObj_DrawLast(void); void BgField_RunFadedPass(void);
}
inline void Callback(void (*fn)(void *), void *arg) { RenderQueue_Select(1); Cmd *c = g_RenderQueue->cur; c->op = 0x1B; c->fn = (void *)fn; c->arg = arg; g_RenderQueue->cur++; g_RenderQueue->cur->op = 0; }
extern "C" void Proc_Render3D(void)
{
    int i;
    ActorLink *n;
    if (!CharaRes_AllReady())
        return;
    if ((!((*(int *)&g_GameState.flags) & 0x40) || ((*(int *)&g_GameState.flags) & 0x80)) && BgField_GetShadowCollision()) {
        Callback(ActorMgr_BeginShadows, 0);
        for (i = 0; i < 4; i++) {
            ActorLink *head = &g_ActorMgr[i].node;
            for (n = head->next; n != head; n = n->next) {
                Actor *a = n->actor;
                if (!(int *)a->effect)
                    continue;
                if (a->stateFlags & (ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED))
                    continue;
                if (a->flags & (ACTOR_CULLED | ACTOR_NO_SHADOW))
                    continue;
                if (a->fadeStep == 5)
                    continue;
                if (!(*((int *)a->effect) & 1))
                    continue;
                Callback(Actor_DrawShadow, a);
            }
        }
        Callback(ActorMgr_EndShadows, 0);
    }
    int m8 = FieldStatus_GetFlags();
    i = 0;
    for (; i < 4; i++) {
        ActorLink *head = &g_ActorMgr[i].node;
        for (n = head->next; n != head; n = n->next) {
            Actor *a = n->actor;
            if (a->stateFlags & (ACTOR_STATE_DISABLED | ACTOR_STATE_INVISIBLE | ACTOR_STATE_SHAPE_DISABLED))
                continue;
            if (a->flags & ACTOR_CULLED)
                continue;
            if (!Event_IsActive() && a->blinkTime && !(a->options & 0x580)) {
                if (a->blinkTime % 8 < 3)
                    continue;
            }
            if (a->fadeStep == 5)
                continue;
            Actor_ApplyOverlay(a);
            Actor_UpdateLightTint(a);
            ((ActorClass *)a)->Draw();
            Actor_EndOverlay(a);
            if (a->flags & ACTOR_DEFEATED)
                continue;
            if (!(m8 & 8))
                continue;
            if (i == 0)
                continue;
            if (a->kind == 2 || a->kind == 3)
                continue;
            if (Event_IsActive())
                continue;
            DungeonHud_DrawNumberAt((Vec4 *)&a->position, a->settings->radius, Chara_GetHp(a), Chara_GetMaxHp(a), Chara_GetMp(a), Chara_GetMaxMp(a), Chara_GetLevel(a), (int)(255.0f - a->fadeStep / 5.0f * 255.0f));
        }
    }
    BgField_RunAnimatedPass();
    FieldObj_DrawFirst();
    FieldObj_DrawNormal();
    BgField_RunOpaquePass();
    FieldObj_DrawLast();
    BgField_RunFadedPass();
}
