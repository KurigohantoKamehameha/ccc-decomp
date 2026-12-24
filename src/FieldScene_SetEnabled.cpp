#include "game/field_scene.h"
#include "game/game_camera.h"
#include "game/save.h"
#include "game/actor_funcs.h"
#include "game/game_flags.h"
#include "game/actor_actions.h"
extern "C" {
typedef unsigned int u32;

typedef struct Node {
    struct Node *next;
    int f4;
    void *obj;
} Node;

struct Iter {
    Node *n;

    Iter() : n(0) {}

    Iter(Node *p) : n(p) {}

    Node *operator->() const { return n; }

    Iter &operator++()
    {
        n = n->next;
        return *this;
    }

    bool operator!=(const Iter &b) const { return n != b.n; }
};

extern GameCamera *g_Camera;
extern char s_shab_pay_01[1], s_E_RED_01[1], s_E_RED_02[1], D_08A2037C[1];
void Task_SetEnabled(void *, int);
void Chara_SetTaskEnabled(int);
void ScreenFx_SaveOrRestore(int);
void Event_SetActive(int);
void ScreenFx_StartFade(int, int, int, int);
void FieldStatus_Remove(int);
int strcmp(const char *, const char *);
int EnemyId_GetRank(int, int);
int Event_Get(void);
void Event_StartLoad(int);
void GameCamera_SetRoll(GameCamera *, float);
void GameCamera_SetFov(GameCamera *, float);
void GameCamera_HaltShake(GameCamera *);
int FieldTrap_IsPoisonOn(void);
int FieldTrap_IsZoneOn(void);
int BgField_Get(void);
void BgField_DeleteGroundEffect(int);

void FieldScene_SetEnabled(FieldScene *self, unsigned char mode, int skip)
{
    Task_SetEnabled(self, mode);
    Iter it;
    for (it = Iter(((Node *)self->children)->next); it != Iter(((Node *)self->children)); ++it) {
        if (it->obj)
            Task_SetEnabled(it->obj, mode);
    }
    Chara_SetTaskEnabled(mode);
    ScreenFx_SaveOrRestore(mode);
    if (skip) {
        if (mode == 0) {
            GameState *g = &g_GameState;
            (*(u32 *)&g->flags) &= ~0x10;
            (*(u32 *)&g->flags) |= 8;
            Event_SetActive(1);
            if ((*(u32 *)&g->flags) & 0x2000)
                ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        }
        return;
    }
    if (mode == 0) {
        (*(u32 *)&g_GameState.flags) &= ~GAME_FIELD_ACTIVE;
        (*(u32 *)&g_GameState.flags) |= GAME_FIELD_SUSPENDED;
        Event_SetActive(1);
        if ((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE)
            ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        return;
    }
    {
        Actor *me = Actor_FindByKind(0);
        if (me) {
            int anim = 0;
            if (self->battle.outcome == 1) {
                if ((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE) {
                    if (g_Save.servantHp <= 0)
                        g_Save.servantHp = 1;
                } else {
                    me->blinkTime = 150;
                    anim = 0x11;
                    FieldStatus_Remove(3);
                }
            } else if (self->battle.outcome == 2) {
                Actor *o;
                me->blinkTime = 150;
                if (!((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE))
                    me->aiEvents |= 0x40000000;
                o = Actor_FindByKind(self->enemyKind);
                if (o) {
                    o->blinkTime = 150;
                    Actor_ResetAiDash(o);
                }
            } else {
                int kind = self->enemyKind;
                if (kind != 2 && kind != 3) {
                    Actor *o = Actor_FindByKind(kind);
                    if (o) {
                        Actor *t;
                        int hit;
                        me->autoWinCount++;
                        if (!me->partner)
                            t = me;
                        else
                            t = me->partner;
                        hit = 0;
                        if (strcmp(o->name, s_shab_pay_01) == 0) {
                            me->aiEvents |= 0x10000000;
                            hit = 1;
                        } else if (strcmp(o->name, s_E_RED_01) == 0) {
                            self->redEnemyWins++;
                            me->aiEvents |= 0x20000000;
                            hit = 1;
                        } else if (strcmp(o->name, s_E_RED_02) == 0) {
                            self->redEnemyWins++;
                            me->aiEvents |= 0x20000000;
                            hit = 1;
                        } else if (strcmp(o->name, D_08A2037C) == 0) {
                            self->redEnemyWins++;
                            me->aiEvents |= 0x20000000;
                            hit = 1;
                        }
                        if (!hit) {
                            if (self->battle.flags & 0x8000) {
                                self->battle.flags &= ~0x8000;
                                me->aiEvents |= 0x4000000;
                            } else {
                                if (!Actor_CompareLevel(t, o))
                                    me->aiEvents |= 4;
                                else
                                    me->aiEvents |= 1;
                            }
                            if (self->battle.flags & 0x200000) {
                                self->battle.flags &= ~0x200000;
                                me->aiEvents |= 0x8000000;
                            }
                        }
                    }
                } else {
                    me->aiEvents |= 0x10;
                }
            }
            me->flags |= 2;
            me->primaryAction = anim;
            me->footprintDelay = 4;
            if (me->partner) {
                me->partner->flags |= 2;
                me->partner->primaryAction = anim;
                me->partner->footprintDelay = 4;
            }
            me->autoBattleTimer += 3;
        }
    }
    {
        int kind = self->enemyKind;
        if (kind == 2 || kind == 3) {
            int anim = 0;
            int hp = 0;
            Actor *o = Actor_FindByKind(2);
            if (o) {
                if (!self->battle.outcome) {
                    anim = 0x11;
                    if (!((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE))
                        hp = 150;
                } else {
                    o->aiEvents |= 0x10;
                }
                if (hp)
                    o->blinkTime = hp;
                o->flags |= 2;
                o->primaryAction = anim;
                if (o->partner) {
                    if (hp)
                        o->partner->blinkTime = hp;
                    o->partner->flags |= 2;
                    o->partner->primaryAction = anim;
                }
            }
        } else {
            Actor *o = Actor_FindByKind(kind);
            if (o) {
                if (self->battle.outcome)
                    o->safeTime = 0;
                if (!(o->flags & 0x20000000) && !self->battle.outcome) {
                    int id;
                    if (o->assetFlags & 1) {
                        o->stateFlags |= 0x200;
                        Actor_SetAction(o, 0x17, 0);
                    } else {
                        o->flags |= 0x80;
                        Actor_SetAction(o, ACTION_DEFEATED, 0);
                    }
                    id = self->enemyRank;
                    if (id != EnemyId_GetRank(o->charaId, o->id)) {
                        Actor *m = Actor_FindByKind(0);
                        if (m)
                            m->aiEvents |= 0x4000;
                    }
                }
            }
        }
    }
    (*(u32 *)&g_GameState.flags) &= ~GAME_FIELD_SUSPENDED;
    (*(u32 *)&g_GameState.flags) &= ~GAME_BATTLE_PENDING;
    if ((*(u32 *)&g_GameState.flags) & GAME_BATTLE_FADE) {
        int ev;
        (*(u32 *)&g_GameState.flags) |= GAME_FIELD_ACTIVE;
        ev = Event_Get();
        if (ev) {
            Event_StartLoad(ev);
            ScreenFx_StartFade(0xFF000000, 0xFF000000, 1, 0);
        }
    } else {
        (*(u32 *)&g_GameState.flags) |= 0x30;
    }
    if (g_Camera) {
        g_Camera->flags |= 2;
        GameCamera_SetRoll(g_Camera, 0.0f);
        GameCamera_SetFov(g_Camera, 0.7853982f);
        g_Camera->flags |= 0x10;
        g_Camera->approachFrames = 5;
        g_Camera->prevMode = g_Camera->mode;
        g_Camera->mode = 1;
        GameCamera_HaltShake(g_Camera);
    }
    ActorMgr_ExpireTimers();
    if (!FieldTrap_IsPoisonOn())
        FieldStatus_Remove(3);
    if (!FieldTrap_IsZoneOn()) {
        int bg = BgField_Get();
        if (bg)
            BgField_DeleteGroundEffect(bg);
    }
}
}
