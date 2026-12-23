#include "game/screen_state.h"
#include "game/layout.h"

struct Msg { int a; int b; unsigned char c; Msg(const Msg &o) : a(o.a), b(o.b), c(o.c) {} };
struct SM { char p[16]; int v; Msg m; };

struct Ent { char p[96]; int f60, f64, f68, f6C, f70, f74, f78; char q[16]; int f8C; };
struct C { char p[80]; Layout a, b; SM sm; char q[0x2F0 - 0x130]; float f2F0, f2F4; char r[20]; int f30C, f310, f314; };
extern "C" {
extern const MethodPtr DungeonSelect_UpdateOpen_method;
extern const char D_089BCAA0[1];
int Layout_PlayMotion(Layout *, int, int, int);
int Layout_TryPlayMotion(Layout *, int, int, int);
int Layout_IsMotionStop(Layout *);
int Layout_IsMotionStopAt(Layout *, int);
void Layout_ResetStep(Layout *);
void Layout_SetStep(Layout *, int);
int Layout_SetPartOffsetNamed(Layout *, const char *, float *);
void DungeonSelect_SetState(SM *, MethodPtr, bool);
void DungeonSelect_SetPhase(SM *, int);
void DungeonSelect_SetParam(SM *, const Msg *);
int MenuInput_IsCrossPressed(unsigned int);
int MenuInput_IsCirclePressed(int);
int MenuInput_SelectUpDown(int *, int, int, bool);
void DungeonSelect_RefreshFloors(C *, int);
int DungeonSelect_CountOpenFloors(C *);
Ent *DungeonSelect_GetFloor(C *, int);
int DungeonSelect_IsFloorCleared(C *, int);
int Flag_Get(int);
}
extern "C" void DungeonSelect_UpdateSelect(C *c)
{
    Msg g = c->sm.m;
    switch (c->sm.v) {
    case 0:
        if (MenuInput_IsCrossPressed(1)) {
            DungeonSelect_SetState(&c->sm, DungeonSelect_UpdateOpen_method, 0);
        } else if (MenuInput_IsCirclePressed(3)) {
            g.b = 0;
            Layout_PlayMotion(&c->b, 4, 1, 0);
            DungeonSelect_SetPhase(&c->sm, 1);
        } else {
            int m = DungeonSelect_CountOpenFloors(c) - 1;
            if (m < 0) m = 0;
            if (MenuInput_SelectUpDown(&g.a, m, 0, 1)) {
                Ent *e = DungeonSelect_GetFloor(c, g.a);
                if (e) {
                    DungeonSelect_RefreshFloors(c, g.a);
                    if (c->f314 != e->f60) {
                        int back = 0;
                        if (e->f60 < c->f314) back = 1;
                        c->f314 = e->f60;
                        if (back == 1) c->f2F4 = c->f314 * -40.0f;
                        Layout_PlayMotion(&c->a, 1, 1, back);
                        Layout_ResetStep(&c->a);
                        DungeonSelect_SetPhase(&c->sm, 4);
                    }
                }
            }
        }
        break;
    case 4:
        if (Layout_IsMotionStopAt(&c->a, 1)) {
            Layout_PlayMotion(&c->a, 1, 1, 0);
            Layout_SetStep(&c->a, 0);
            if (c->f314 > 0) c->f2F4 = c->f314 * -40.0f;
            else if (c->f314 == 0) c->f2F4 = 0.0f;
            DungeonSelect_SetPhase(&c->sm, 0);
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&c->b)) DungeonSelect_SetPhase(&c->sm, 2);
        break;
    case 2:
        if (MenuInput_IsCrossPressed(1)) {
            Layout_PlayMotion(&c->b, 4, 1, 1);
            DungeonSelect_SetPhase(&c->sm, 3);
        } else if (MenuInput_IsCirclePressed(3)) {
            Ent *e = DungeonSelect_GetFloor(c, g.a);
            if (e) {
                int v = g.b == 0 ? e->f64 : e->f68;
                if (Flag_Get(e->f8C)) v = g.b == 0 ? e->f6C : e->f70;
                c->f30C = v;
                c->f310 = g.b == 0 ? e->f74 : e->f78;
                DungeonSelect_SetState(&c->sm, DungeonSelect_UpdateOpen_method, 0);
            }
            DungeonSelect_SetState(&c->sm, DungeonSelect_UpdateOpen_method, 0);
        } else if (DungeonSelect_IsFloorCleared(c, g.a)) {
            MenuInput_SelectUpDown(&g.b, 1, 0, 1);
        }
        break;
    case 3:
        if (Layout_IsMotionStop(&c->b)) {
            Layout_TryPlayMotion(&c->b, 5, 0, 0);
            DungeonSelect_SetPhase(&c->sm, 0);
        }
        break;
    }
    Layout_SetPartOffsetNamed(&c->a, D_089BCAA0, &c->f2F0);
    DungeonSelect_SetParam(&c->sm, &g);
}
