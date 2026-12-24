#include "game/screen_state.h"
#include "game/layout.h"

struct Msg {
    int a;
    int b;
    unsigned char c;

    Msg(const Msg &o) : a(o.a), b(o.b), c(o.c) {}
};

struct SM {
    char p[16];
    int v;
    Msg m;
};

struct Ent {
    char p[96];
    int chapter, area, clearedArea, altArea, altClearedArea, entry, clearedEntry;
    char q[16];
    int altFlag;
};

struct C {
    char p[80];
    Layout a, b;
    SM sm;
    char q[0x2F0 - 0x130];
    float scrollX, scrollY;
    char r[20];
    int requestArea, requestEntry, chapter;
};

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
            if (m < 0)
                m = 0;
            if (MenuInput_SelectUpDown(&g.a, m, 0, 1)) {
                Ent *e = DungeonSelect_GetFloor(c, g.a);
                if (e) {
                    DungeonSelect_RefreshFloors(c, g.a);
                    if (c->chapter != e->chapter) {
                        int back = 0;
                        if (e->chapter < c->chapter)
                            back = 1;
                        c->chapter = e->chapter;
                        if (back == 1)
                            c->scrollY = c->chapter * -40.0f;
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
            if (c->chapter > 0)
                c->scrollY = c->chapter * -40.0f;
            else if (c->chapter == 0)
                c->scrollY = 0.0f;
            DungeonSelect_SetPhase(&c->sm, 0);
        }
        break;
    case 1:
        if (Layout_IsMotionStop(&c->b))
            DungeonSelect_SetPhase(&c->sm, 2);
        break;
    case 2:
        if (MenuInput_IsCrossPressed(1)) {
            Layout_PlayMotion(&c->b, 4, 1, 1);
            DungeonSelect_SetPhase(&c->sm, 3);
        } else if (MenuInput_IsCirclePressed(3)) {
            Ent *e = DungeonSelect_GetFloor(c, g.a);
            if (e) {
                int v = g.b == 0 ? e->area : e->clearedArea;
                if (Flag_Get(e->altFlag))
                    v = g.b == 0 ? e->altArea : e->altClearedArea;
                c->requestArea = v;
                c->requestEntry = g.b == 0 ? e->entry : e->clearedEntry;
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
    Layout_SetPartOffsetNamed(&c->a, D_089BCAA0, &c->scrollX);
    DungeonSelect_SetParam(&c->sm, &g);
}
