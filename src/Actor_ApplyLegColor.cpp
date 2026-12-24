#include "game/actor.h"

struct Pair { int from, to; };

extern "C" {
extern const Pair g_FemalePantsColors0[1];
extern const Pair g_FemaleLegColors0[1];
extern const Pair g_FemaleLegAltColors0[1];
extern const Pair g_FemalePantsColors1[1];
extern const Pair g_FemaleLegColors1[1];
extern const Pair g_FemaleLegAltColors1[1];
extern const Pair g_FemalePantsColors2[1];
extern const Pair g_FemalePantsColors3[1];
extern const Pair g_FemaleLegColors3[1];
extern const Pair g_FemaleLegAltColors3[1];
extern const Pair g_FemalePantsColors4[1];
extern const Pair g_FemaleLegColors4[1];
extern const Pair g_FemaleLegAltColors4[1];
extern const Pair g_MaleHandColors1[1];
extern const Pair g_MaleHandColors2[1];
extern const Pair g_MaleHandColors3[1];
extern const Pair g_MaleHandColors4[1];

int CostumeColor_GetRgb(int, float *, float *, float *); int Actor_GetFemaleCostumePart1(Actor *); int Actor_GetVariant(Actor *); int Actor_GetMaleCostumePart1(Actor *); int Actor_GetGlassColorId(Actor *); void Actor_SetColorIds(Actor *, int, int);
void Actor_SetLegColor(Actor *, int, int); void Actor_SetPantsColor(Actor *, int, int); void Actor_SetHandColor(Actor *, int, int);
}
extern "C" bool Actor_ApplyLegColor(int id, Actor *actor)
{
    float r, g, b;
    if (actor && actor->costumePack) {
        r = 255.0f;
        g = 255.0f;
        b = 255.0f;
        if (CostumeColor_GetRgb(id, &r, &g, &b)) {
            if (actor->id == 1) {
                int n = id - 1;
                int c = n;
                int m = n;
                int type = Actor_GetFemaleCostumePart1(actor);
                if (type != 1) {
                    if (n == 0)
                        c = 10;
                    else if (n == 10)
                        c = 0;
                }
                bool leg = true;
                int pose = Actor_GetVariant(actor);
                if (pose == 2 || pose == 3)
                    leg = 0;
                switch (type) {
                case 0:
                    int from, to;
                    if (leg) {
                        Actor_SetLegColor(actor, g_FemaleLegColors0[m].from, g_FemaleLegColors0[n].to);
                        from = g_FemalePantsColors0[c].from;
                        to = g_FemalePantsColors0[n].to;
                    } else {
                        Actor_SetLegColor(actor, g_FemaleLegAltColors0[m].from, g_FemaleLegAltColors0[n].to);
                        from = g_FemalePantsColors0[c].from;
                        to = g_FemalePantsColors0[n].to;
                    }
                    Actor_SetPantsColor(actor, from, to);
                    break;
                case 1:
                    {
                        int from, to;
                        if (leg) {
                            Actor_SetLegColor(actor, g_FemaleLegColors1[m].from, g_FemaleLegColors1[n].to);
                            from = g_FemalePantsColors1[c].from;
                            to = g_FemalePantsColors1[n].to;
                        } else {
                            Actor_SetLegColor(actor, g_FemaleLegAltColors1[m].from, g_FemaleLegAltColors1[n].to);
                            from = g_FemalePantsColors1[c].from;
                            to = g_FemalePantsColors1[n].to;
                        }
                        Actor_SetPantsColor(actor, from, to);
                    }
                    break;
                case 2:
                    Actor_SetPantsColor(actor, g_FemalePantsColors2[c].from, g_FemalePantsColors2[n].to);
                    break;
                case 3:
                    {
                        int from, to;
                        if (leg) {
                            Actor_SetLegColor(actor, g_FemaleLegColors3[m].from, g_FemaleLegColors3[n].to);
                            from = g_FemalePantsColors3[c].from;
                            to = g_FemalePantsColors3[n].to;
                        } else {
                            Actor_SetLegColor(actor, g_FemaleLegAltColors3[m].from, g_FemaleLegAltColors3[n].to);
                            from = g_FemalePantsColors3[c].from;
                            to = g_FemalePantsColors3[n].to;
                        }
                        Actor_SetPantsColor(actor, from, to);
                    }
                    break;
                case 4:
                    {
                        int from, to;
                        if (leg) {
                            Actor_SetLegColor(actor, g_FemaleLegColors4[m].from, g_FemaleLegColors4[n].to);
                            from = g_FemalePantsColors4[c].from;
                            to = g_FemalePantsColors4[n].to;
                        } else {
                            Actor_SetLegColor(actor, g_FemaleLegAltColors4[m].from, g_FemaleLegAltColors4[n].to);
                            from = g_FemalePantsColors4[c].from;
                            to = g_FemalePantsColors4[n].to;
                        }
                        Actor_SetPantsColor(actor, from, to);
                    }
                    break;
                }
            } else if (actor->id == 0) {
                int n = id - 1;
                switch (Actor_GetMaleCostumePart1(actor)) {
                case 0:
                    break;
                case 1:
                    Actor_SetHandColor(actor, g_MaleHandColors1[n].from, g_MaleHandColors1[n].to);
                    break;
                case 2:
                    Actor_SetHandColor(actor, g_MaleHandColors2[n].from, g_MaleHandColors2[n].to);
                    break;
                case 3:
                    Actor_SetHandColor(actor, g_MaleHandColors3[n].from, g_MaleHandColors3[n].to);
                    break;
                case 4:
                    Actor_SetHandColor(actor, g_MaleHandColors4[n].from, g_MaleHandColors4[n].to);
                    break;
                }
            }
            Actor_SetColorIds(actor, Actor_GetGlassColorId(actor), id);
            return 1;
        }
    }
    return 0;
}
