#include "game/layout.h"
#include "game/name_entry.h"
#include "game/popup_dialog_funcs.h"
#include "game/name_entry_funcs.h"
#include "game/scroll_bar_funcs.h"
extern "C" {
struct F {
    char p[0x29];
    unsigned char done;

    bool Done() { return done; }
};

void NameEntry_UpdateListScroll(NameEntry *);
int NameEntry_IsState(void *, const char *);
void Layout_ShowPartNamed(void *, const char *, int);
void Layout_Update(void *);
extern const char NameEntry_UpdateName_method[1], NameEntry_UpdateNick_method[1], s_select_base_add[1];

inline bool Done(F *f)
{
    return f->done;
}

void NameEntry_Update(NameEntry *entry)
{
    NameEntry_CallState(((char *)&entry->state), entry);
    NameEntry_UpdateListScroll(entry);
    NameEntry_UpdateTextColors(entry);
    int show = 0;
    if (NameEntry_IsState(((char *)&entry->state), NameEntry_UpdateName_method) ||
        NameEntry_IsState(((char *)&entry->state), NameEntry_UpdateNick_method)) {
        NameEntry_SetDefaultNames((NameScreen *)entry);
        if (entry->layout.motion != 14)
            show = 1;
    }
    Layout_ShowPartNamed(((char *)&entry->layout), s_select_base_add, show);
    Layout_Update(((char *)&entry->layout));
    PopupDialog_Update((SvtSelect *)&entry->dialog);
    ScrollBar_Update((BarData *)&entry->scrollBar);
    F *f = ((F *)&entry->params);
    if (f->done)
        NameEntry_Close();
}
}
