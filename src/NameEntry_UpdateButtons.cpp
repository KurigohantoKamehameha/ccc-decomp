#include "game/layout.h"
#include "game/name_entry.h"
extern "C" {
struct Pad2 {
    char p[0x14];
    int pressed1;

    bool Off() { return pressed1 == 0; }
};

extern Pad2 g_Pad;

int MenuInput_IsCrossPressed(bool);
int MenuInput_IsCirclePressed(int);
int Se_Play(int);
int NameEntry_HasFamilyName(NameEntry *);
int NameEntry_HasGivenName(NameEntry *);
int NameEntry_HasNick(NameEntry *);
void Layout_PlayMotion(Layout *, int, int, int);

int NameEntry_UpdateButtons(NameEntry *entry, int locked, int se)
{
    if (MenuInput_IsCrossPressed(1)) {
        if (entry->column != 0 || entry->tab != 3) {
            entry->column = 0;
            entry->tab = 3;
        } else
            return -1;
    }
    if (g_Pad.Off() == 1) {
        entry->column = 0;
        entry->tab = 4;
        Se_Play(se);
    }
    entry->error = 0;
    if (MenuInput_IsCirclePressed(-1) && entry->column == 0) {
        if (entry->tab == 4) {
            if (!locked) {
                int err = -1;
                int a = NameEntry_HasFamilyName(entry);
                int b = NameEntry_HasGivenName(entry);
                if (!(a | b))
                    err = -5;
                else {
                    if (!a)
                        err = -3;
                    if (!b)
                        err = -4;
                }
                if (err != -1) {
                    entry->error = err;
                    Se_Play(7);
                } else
                    Se_Play(se);
            } else {
                if (!NameEntry_HasNick(entry)) {
                    entry->error = -6;
                    Se_Play(7);
                } else
                    Se_Play(se);
            }
            return 1;
        } else if (entry->tab == 3) {
            Se_Play(5);
            return -1;
        }
    }
    if (!locked) {
        if (entry->column)
            Layout_PlayMotion(&entry->layout, 7, 0, 0);
        else
            Layout_PlayMotion(&entry->layout, 8, 0, 0);
    } else {
        if (entry->column)
            Layout_PlayMotion(&entry->layout, 9, 0, 0);
        else
            Layout_PlayMotion(&entry->layout, 10, 0, 0);
    }
    return 0;
}
}
