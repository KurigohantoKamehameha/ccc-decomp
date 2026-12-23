#include "game/layout.h"

extern "C" {
struct Pad2 { char p[0x14]; int f14; bool Off() { return f14 == 0; } };
extern Pad2 g_Pad;
struct S { char p[0x60]; Layout lay; char padC0[0x250]; int mode, tab; char q[0x1C]; int err; };
int MenuInput_IsCrossPressed(bool);
int MenuInput_IsCirclePressed(int);
int Se_Play(int);
int NameEntry_HasFamilyName(S *);
int NameEntry_HasGivenName(S *);
int NameEntry_HasNick(S *);
void Layout_PlayMotion(Layout *, int, int, int);
int NameEntry_UpdateButtons(S *s, int locked, int se)
{
    if (MenuInput_IsCrossPressed(1)) {
        if (s->mode != 0 || s->tab != 3) {
            s->mode = 0;
            s->tab = 3;
        } else
            return -1;
    }
    if (g_Pad.Off() == 1) {
        s->mode = 0;
        s->tab = 4;
        Se_Play(se);
    }
    s->err = 0;
    if (MenuInput_IsCirclePressed(-1) && s->mode == 0) {
        if (s->tab == 4) {
            if (!locked) {
                int err = -1;
                int a = NameEntry_HasFamilyName(s);
                int b = NameEntry_HasGivenName(s);
                if (!(a | b))
                    err = -5;
                else {
                    if (!a)
                        err = -3;
                    if (!b)
                        err = -4;
                }
                if (err != -1) {
                    s->err = err;
                    Se_Play(7);
                } else
                    Se_Play(se);
            } else {
                if (!NameEntry_HasNick(s)) {
                    s->err = -6;
                    Se_Play(7);
                } else
                    Se_Play(se);
            }
            return 1;
        } else if (s->tab == 3) {
            Se_Play(5);
            return -1;
        }
    }
    if (!locked) {
        if (s->mode)
            Layout_PlayMotion(&s->lay, 7, 0, 0);
        else
            Layout_PlayMotion(&s->lay, 8, 0, 0);
    } else {
        if (s->mode)
            Layout_PlayMotion(&s->lay, 9, 0, 0);
        else
            Layout_PlayMotion(&s->lay, 10, 0, 0);
    }
    return 0;
}
}
