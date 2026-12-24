#include "game/actor.h"

struct Pair { int from, to; };

extern "C" {
extern const Pair D_089AB610[1];
extern const Pair D_089A9B10[1];
extern const Pair D_089AA890[1];
extern const Pair D_089AB970[1];
extern const Pair D_089A9E70[1];
extern const Pair D_089AABF0[1];
extern const Pair D_089ABCD0[1];
extern const Pair D_089AC030[1];
extern const Pair D_089AA1D0[1];
extern const Pair D_089AAF50[1];
extern const Pair D_089AC390[1];
extern const Pair D_089AA530[1];
extern const Pair D_089AB2B0[1];
extern const Pair D_089A8D90[1];
extern const Pair D_089A90F0[1];
extern const Pair D_089A9450[1];
extern const Pair D_089A97B0[1];

int CostumeColor_GetRgb(int, float *, float *, float *); int Actor_GetFemaleCostumePart1(Actor *); int Actor_GetVariant(Actor *); int Actor_GetMaleCostumePart1(Actor *); int Actor_GetGlassColorId(Actor *); void Actor_SetColorIds(Actor *, int, int);
void Actor_SetLegColor(Actor *, int, int); void Actor_SetPantsColor(Actor *, int, int); void Actor_SetHandColor(Actor *, int, int);
}
extern "C" bool Actor_ApplyLegColor(int id, Actor *a)
{
    float r, g, b;
    if (a && a->f9E4) {
        r = 255.0f;
        g = 255.0f;
        b = 255.0f;
        if (CostumeColor_GetRgb(id, &r, &g, &b)) {
            if (a->id == 1) {
                int n = id - 1;
                int c = n;
                int m = n;
                int type = Actor_GetFemaleCostumePart1(a);
                if (type != 1) {
                    if (n == 0)
                        c = 10;
                    else if (n == 10)
                        c = 0;
                }
                bool leg = true;
                int pose = Actor_GetVariant(a);
                if (pose == 2 || pose == 3)
                    leg = 0;
                switch (type) {
                case 0:
                    int from, to;
                    if (leg) {
                        Actor_SetLegColor(a, D_089A9B10[m].from, D_089A9B10[n].to);
                        from = D_089AB610[c].from;
                        to = D_089AB610[n].to;
                    } else {
                        Actor_SetLegColor(a, D_089AA890[m].from, D_089AA890[n].to);
                        from = D_089AB610[c].from;
                        to = D_089AB610[n].to;
                    }
                    Actor_SetPantsColor(a, from, to);
                    break;
                case 1:
                    {
                        int from, to;
                        if (leg) {
                            Actor_SetLegColor(a, D_089A9E70[m].from, D_089A9E70[n].to);
                            from = D_089AB970[c].from;
                            to = D_089AB970[n].to;
                        } else {
                            Actor_SetLegColor(a, D_089AABF0[m].from, D_089AABF0[n].to);
                            from = D_089AB970[c].from;
                            to = D_089AB970[n].to;
                        }
                        Actor_SetPantsColor(a, from, to);
                    }
                    break;
                case 2:
                    Actor_SetPantsColor(a, D_089ABCD0[c].from, D_089ABCD0[n].to);
                    break;
                case 3:
                    {
                        int from, to;
                        if (leg) {
                            Actor_SetLegColor(a, D_089AA1D0[m].from, D_089AA1D0[n].to);
                            from = D_089AC030[c].from;
                            to = D_089AC030[n].to;
                        } else {
                            Actor_SetLegColor(a, D_089AAF50[m].from, D_089AAF50[n].to);
                            from = D_089AC030[c].from;
                            to = D_089AC030[n].to;
                        }
                        Actor_SetPantsColor(a, from, to);
                    }
                    break;
                case 4:
                    {
                        int from, to;
                        if (leg) {
                            Actor_SetLegColor(a, D_089AA530[m].from, D_089AA530[n].to);
                            from = D_089AC390[c].from;
                            to = D_089AC390[n].to;
                        } else {
                            Actor_SetLegColor(a, D_089AB2B0[m].from, D_089AB2B0[n].to);
                            from = D_089AC390[c].from;
                            to = D_089AC390[n].to;
                        }
                        Actor_SetPantsColor(a, from, to);
                    }
                    break;
                }
            } else if (a->id == 0) {
                int n = id - 1;
                switch (Actor_GetMaleCostumePart1(a)) {
                case 0:
                    break;
                case 1:
                    Actor_SetHandColor(a, D_089A8D90[n].from, D_089A8D90[n].to);
                    break;
                case 2:
                    Actor_SetHandColor(a, D_089A90F0[n].from, D_089A90F0[n].to);
                    break;
                case 3:
                    Actor_SetHandColor(a, D_089A9450[n].from, D_089A9450[n].to);
                    break;
                case 4:
                    Actor_SetHandColor(a, D_089A97B0[n].from, D_089A97B0[n].to);
                    break;
                }
            }
            Actor_SetColorIds(a, Actor_GetGlassColorId(a), id);
            return 1;
        }
    }
    return 0;
}
