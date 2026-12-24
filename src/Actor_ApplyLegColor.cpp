#include "game/actor.h"
#include "game/costume.h"

extern "C" {
extern const ColorPair g_FemalePantsColors0[1];
extern const ColorPair g_FemaleLegColors0[1];
extern const ColorPair g_FemaleLegAltColors0[1];
extern const ColorPair g_FemalePantsColors1[1];
extern const ColorPair g_FemaleLegColors1[1];
extern const ColorPair g_FemaleLegAltColors1[1];
extern const ColorPair g_FemalePantsColors2[1];
extern const ColorPair g_FemalePantsColors3[1];
extern const ColorPair g_FemaleLegColors3[1];
extern const ColorPair g_FemaleLegAltColors3[1];
extern const ColorPair g_FemalePantsColors4[1];
extern const ColorPair g_FemaleLegColors4[1];
extern const ColorPair g_FemaleLegAltColors4[1];
extern const ColorPair g_MaleHandColors1[1];
extern const ColorPair g_MaleHandColors2[1];
extern const ColorPair g_MaleHandColors3[1];
extern const ColorPair g_MaleHandColors4[1];

int CostumeColor_GetRgb(int, float *, float *, float *);
int Actor_GetFemaleCostumePart1(Actor *);
int Actor_GetVariant(Actor *);
int Actor_GetMaleCostumePart1(Actor *);
int Actor_GetGlassColorId(Actor *);
void Actor_SetColorIds(Actor *, int, int);
void Actor_SetLegColor(Actor *, int, int);
void Actor_SetPantsColor(Actor *, int, int);
void Actor_SetHandColor(Actor *, int, int);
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
                int color = id - 1;
                int pantsFrom = color;
                int legFrom = color;
                int type = Actor_GetFemaleCostumePart1(actor);
                if (type != 1) {
                    if (color == 0)
                        pantsFrom = 10;
                    else if (color == 10)
                        pantsFrom = 0;
                }
                bool bareLegs = true;
                int variant = Actor_GetVariant(actor);
                if (variant == 2 || variant == 3)
                    bareLegs = false;
                switch (type) {
                case 0:
                    int from, to;
                    if (bareLegs) {
                        Actor_SetLegColor(actor, g_FemaleLegColors0[legFrom].from, g_FemaleLegColors0[color].to);
                        from = g_FemalePantsColors0[pantsFrom].from;
                        to = g_FemalePantsColors0[color].to;
                    } else {
                        Actor_SetLegColor(actor, g_FemaleLegAltColors0[legFrom].from, g_FemaleLegAltColors0[color].to);
                        from = g_FemalePantsColors0[pantsFrom].from;
                        to = g_FemalePantsColors0[color].to;
                    }
                    Actor_SetPantsColor(actor, from, to);
                    break;
                case 1:
                    {
                        int from, to;
                        if (bareLegs) {
                            Actor_SetLegColor(actor, g_FemaleLegColors1[legFrom].from, g_FemaleLegColors1[color].to);
                            from = g_FemalePantsColors1[pantsFrom].from;
                            to = g_FemalePantsColors1[color].to;
                        } else {
                            Actor_SetLegColor(actor, g_FemaleLegAltColors1[legFrom].from, g_FemaleLegAltColors1[color].to);
                            from = g_FemalePantsColors1[pantsFrom].from;
                            to = g_FemalePantsColors1[color].to;
                        }
                        Actor_SetPantsColor(actor, from, to);
                    }
                    break;
                case 2:
                    Actor_SetPantsColor(actor, g_FemalePantsColors2[pantsFrom].from, g_FemalePantsColors2[color].to);
                    break;
                case 3:
                    {
                        int from, to;
                        if (bareLegs) {
                            Actor_SetLegColor(actor, g_FemaleLegColors3[legFrom].from, g_FemaleLegColors3[color].to);
                            from = g_FemalePantsColors3[pantsFrom].from;
                            to = g_FemalePantsColors3[color].to;
                        } else {
                            Actor_SetLegColor(actor, g_FemaleLegAltColors3[legFrom].from, g_FemaleLegAltColors3[color].to);
                            from = g_FemalePantsColors3[pantsFrom].from;
                            to = g_FemalePantsColors3[color].to;
                        }
                        Actor_SetPantsColor(actor, from, to);
                    }
                    break;
                case 4:
                    {
                        int from, to;
                        if (bareLegs) {
                            Actor_SetLegColor(actor, g_FemaleLegColors4[legFrom].from, g_FemaleLegColors4[color].to);
                            from = g_FemalePantsColors4[pantsFrom].from;
                            to = g_FemalePantsColors4[color].to;
                        } else {
                            Actor_SetLegColor(actor, g_FemaleLegAltColors4[legFrom].from, g_FemaleLegAltColors4[color].to);
                            from = g_FemalePantsColors4[pantsFrom].from;
                            to = g_FemalePantsColors4[color].to;
                        }
                        Actor_SetPantsColor(actor, from, to);
                    }
                    break;
                }
            } else if (actor->id == 0) {
                int color = id - 1;
                switch (Actor_GetMaleCostumePart1(actor)) {
                case 0:
                    break;
                case 1:
                    Actor_SetHandColor(actor, g_MaleHandColors1[color].from, g_MaleHandColors1[color].to);
                    break;
                case 2:
                    Actor_SetHandColor(actor, g_MaleHandColors2[color].from, g_MaleHandColors2[color].to);
                    break;
                case 3:
                    Actor_SetHandColor(actor, g_MaleHandColors3[color].from, g_MaleHandColors3[color].to);
                    break;
                case 4:
                    Actor_SetHandColor(actor, g_MaleHandColors4[color].from, g_MaleHandColors4[color].to);
                    break;
                }
            }
            Actor_SetColorIds(actor, Actor_GetGlassColorId(actor), id);
            return 1;
        }
    }
    return 0;
}
