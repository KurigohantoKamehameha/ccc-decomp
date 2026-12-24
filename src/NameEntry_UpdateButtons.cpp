#include "game/layout.h"
#include "game/name_entry.h"
extern "C" {
struct Pad2 { char p[0x14]; int f14; bool Off() { return f14 == 0; } };
extern Pad2 g_Pad;

int MenuInput_IsCrossPressed(bool);
int MenuInput_IsCirclePressed(int);
int Se_Play(int);
int NameEntry_HasFamilyName(NameEntry *);
int NameEntry_HasGivenName(NameEntry *);
int NameEntry_HasNick(NameEntry *);
void Layout_PlayMotion(Layout *, int, int, int);
int NameEntry_UpdateButtons(NameEntry *s, int locked, int se)
{
    if (MenuInput_IsCrossPressed(1)) {
        if (s->f310 != 0 || s->f314 != 3) {
            s->f310 = 0;
            s->f314 = 3;
        } else
            return -1;
    }
    if (g_Pad.Off() == 1) {
        s->f310 = 0;
        s->f314 = 4;
        Se_Play(se);
    }
    s->f334 = 0;
    if (MenuInput_IsCirclePressed(-1) && s->f310 == 0) {
        if (s->f314 == 4) {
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
                    s->f334 = err;
                    Se_Play(7);
                } else
                    Se_Play(se);
            } else {
                if (!NameEntry_HasNick(s)) {
                    s->f334 = -6;
                    Se_Play(7);
                } else
                    Se_Play(se);
            }
            return 1;
        } else if (s->f314 == 3) {
            Se_Play(5);
            return -1;
        }
    }
    if (!locked) {
        if (s->f310)
            Layout_PlayMotion(&s->layout, 7, 0, 0);
        else
            Layout_PlayMotion(&s->layout, 8, 0, 0);
    } else {
        if (s->f310)
            Layout_PlayMotion(&s->layout, 9, 0, 0);
        else
            Layout_PlayMotion(&s->layout, 10, 0, 0);
    }
    return 0;
}
}
