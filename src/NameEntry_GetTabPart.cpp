#include "game/name_entry_funcs.h"

extern "C" {
extern char s_tab_font00[1], s_tab_font01[1], s_tab_font02[1], s_tab_font03[1], s_tab_font04[1];

char *NameEntry_GetTabPart(NameEntry *nameEntry, int i)
{
    char *r = 0;
    switch (i) {
    case 0:
        return s_tab_font00;
    case 1:
        return s_tab_font01;
    case 2:
        return s_tab_font02;
    case 3:
        return s_tab_font03;
    case 4:
        r = s_tab_font04;
    }
    return r;
}
}
