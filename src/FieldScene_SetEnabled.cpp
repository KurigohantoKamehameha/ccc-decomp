#include "game/field_scene.h"
#include "game/game_camera.h"
extern "C" {
typedef unsigned int u32;
typedef struct Actor { char p0[0x14]; int f14; char p18[4]; u32 f1C; u32 f20; char p24[0x10]; int f34; char p38[8]; u32 f40; char p44[8]; u32 f4C; char p50[0x84]; int fD4; char pD8[0xC]; int fE4; char pE8[0x2E4]; int f3CC; char p3D0[0x10]; int f3E0; char p3E4[0x550]; struct Actor *f934; char p938[0x20]; int f958; char p95C[0x34]; char name[0x1200]; int f1B90; } Actor;
typedef struct Node { struct Node *next; int f4; void *obj; } Node;
struct Iter {
    Node *n;
    Iter() : n(0) {}
    Iter(Node *p) : n(p) {}
    Node *operator->() const { return n; }
    Iter &operator++() { n = n->next; return *this; }
    bool operator!=(const Iter &b) const { return n != b.n; }
};

typedef struct State { int f0; u32 flags; } State;
typedef struct Sv { char p[0xF00]; int fF00; } Sv;

extern State g_GameState;
extern Sv g_Save;
extern GameCamera *g_Camera;
extern char D_08A20358[1], D_08A20364[1], D_08A20370[1], D_08A2037C[1];
void Task_SetEnabled(void *, int);
void Chara_SetTaskEnabled(int);
void ScreenFx_SaveOrRestore(int);
void Event_SetActive(int);
void ScreenFx_StartFade(int, int, int, int);
Actor *Actor_FindByKind(int);
void FieldStatus_Remove(int);
void Actor_ResetAiDash(Actor *);
int strcmp(const char *, const char *);
int Actor_CompareLevel(Actor *, Actor *);
void Actor_SetAction(Actor *, int, int);
int EnemyId_GetRank(int, int);
int Event_Get(void);
void Event_StartLoad(int);
void GameCamera_SetRoll(GameCamera *, float);
void GameCamera_SetFov(GameCamera *, float);
void GameCamera_HaltShake(GameCamera *);
void func_08829A1C(void);
int FieldTrap_IsPoisonOn(void);
int FieldTrap_IsZoneOn(void);
int BgField_Get(void);
void BgField_DeleteGroundEffect(int);
void FieldScene_SetEnabled(FieldScene *self, unsigned char mode, int skip)
{
    Task_SetEnabled(self, mode);
    Iter it;
    for (it = Iter(((Node *)self->f4)->next); it != Iter(((Node *)self->f4)); ++it) {
        if (it->obj) Task_SetEnabled(it->obj, mode);
    }
    Chara_SetTaskEnabled(mode);
    ScreenFx_SaveOrRestore(mode);
    if (skip) {
        if (mode == 0) {
            State *g = &g_GameState;
            g->flags &= ~0x10;
            g->flags |= 8;
            Event_SetActive(1);
            if (g->flags & 0x2000) ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        }
        return;
    }
    if (mode == 0) {
        g_GameState.flags &= ~0x10;
        g_GameState.flags |= 8;
        Event_SetActive(1);
        if (g_GameState.flags & 0x2000) ScreenFx_StartFade(0, 0xFF000000, 1, 0);
        return;
    }
    {
        Actor *me = Actor_FindByKind(0);
        if (me) {
            int anim = 0;
            if (self->f1D0 == 1) {
                if (g_GameState.flags & 0x2000) {
                    if (g_Save.fF00 <= 0) g_Save.fF00 = 1;
                } else {
                    me->fD4 = 150;
                    anim = 0x11;
                    FieldStatus_Remove(3);
                }
            } else if (self->f1D0 == 2) {
                Actor *o;
                me->fD4 = 150;
                if (!(g_GameState.flags & 0x2000)) me->f4C |= 0x40000000;
                o = Actor_FindByKind(self->enemyKind);
                if (o) {
                    o->fD4 = 150;
                    Actor_ResetAiDash(o);
                }
            } else {
                int kind = self->enemyKind;
                if (kind != 2 && kind != 3) {
                    Actor *o = Actor_FindByKind(kind);
                    if (o) {
                        Actor *t;
                        int hit;
                        me->f3E0++;
                        if (!me->f934) t = me; else t = me->f934;
                        hit = 0;
                        if (strcmp(o->name, D_08A20358) == 0) {
                            me->f4C |= 0x10000000;
                            hit = 1;
                        } else if (strcmp(o->name, D_08A20364) == 0) {
                            self->f74++;
                            me->f4C |= 0x20000000;
                            hit = 1;
                        } else if (strcmp(o->name, D_08A20370) == 0) {
                            self->f74++;
                            me->f4C |= 0x20000000;
                            hit = 1;
                        } else if (strcmp(o->name, D_08A2037C) == 0) {
                            self->f74++;
                            me->f4C |= 0x20000000;
                            hit = 1;
                        }
                        if (!hit) {
                            if (self->trapFlags & 0x8000) {
                                self->trapFlags &= ~0x8000;
                                me->f4C |= 0x4000000;
                            } else {
                                if (!Actor_CompareLevel(t, o)) me->f4C |= 4;
                                else me->f4C |= 1;
                            }
                            if (self->trapFlags & 0x200000) {
                                self->trapFlags &= ~0x200000;
                                me->f4C |= 0x8000000;
                            }
                        }
                    }
                } else {
                    me->f4C |= 0x10;
                }
            }
            me->f1C |= 2;
            me->f34 = anim;
            me->f958 = 4;
            if (me->f934) {
                me->f934->f1C |= 2;
                me->f934->f34 = anim;
                me->f934->f958 = 4;
            }
            me->f3CC += 3;
        }
    }
    {
        int kind = self->enemyKind;
        if (kind == 2 || kind == 3) {
            int anim = 0;
            int hp = 0;
            Actor *o = Actor_FindByKind(2);
            if (o) {
                if (!self->f1D0) {
                    anim = 0x11;
                    if (!(g_GameState.flags & 0x2000)) hp = 150;
                } else {
                    o->f4C |= 0x10;
                }
                if (hp) o->fD4 = hp;
                o->f1C |= 2;
                o->f34 = anim;
                if (o->f934) {
                    if (hp) o->f934->fD4 = hp;
                    o->f934->f1C |= 2;
                    o->f934->f34 = anim;
                }
            }
        } else {
            Actor *o = Actor_FindByKind(kind);
            if (o) {
                if (self->f1D0) o->fE4 = 0;
                if (!(o->f1C & 0x20000000) && !self->f1D0) {
                    int id;
                    if (o->f20 & 1) {
                        o->f40 |= 0x200;
                        Actor_SetAction(o, 0x17, 0);
                    } else {
                        o->f1C |= 0x80;
                        Actor_SetAction(o, 0x11, 0);
                    }
                    id = self->f64;
                    if (id != EnemyId_GetRank(o->f1B90, o->f14)) {
                        Actor *m = Actor_FindByKind(0);
                        if (m) m->f4C |= 0x4000;
                    }
                }
            }
        }
    }
    g_GameState.flags &= ~8;
    g_GameState.flags &= ~2;
    if (g_GameState.flags & 0x2000) {
        int ev;
        g_GameState.flags |= 0x10;
        ev = Event_Get();
        if (ev) {
            Event_StartLoad(ev);
            ScreenFx_StartFade(0xFF000000, 0xFF000000, 1, 0);
        }
    } else {
        g_GameState.flags |= 0x30;
    }
    if (g_Camera) {
        g_Camera->flags |= 2;
        GameCamera_SetRoll(g_Camera, 0.0f);
        GameCamera_SetFov(g_Camera, 0.7853982f);
        g_Camera->flags |= 0x10;
        g_Camera->f3D4 = 5;
        g_Camera->prevMode = g_Camera->mode;
        g_Camera->mode = 1;
        GameCamera_HaltShake(g_Camera);
    }
    func_08829A1C();
    if (!FieldTrap_IsPoisonOn()) FieldStatus_Remove(3);
    if (!FieldTrap_IsZoneOn()) {
        int bg = BgField_Get();
        if (bg) BgField_DeleteGroundEffect(bg);
    }
}
}
