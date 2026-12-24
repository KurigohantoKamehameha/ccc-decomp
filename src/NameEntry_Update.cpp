#include "game/layout.h"
#include "game/name_entry.h"
extern "C" {
struct F { char p[0x29]; unsigned char done; bool Done() { return done; } };

void NameEntry_CallState(void *, NameEntry *); void NameEntry_UpdateListScroll(NameEntry *); void NameEntry_UpdateTextColors(NameEntry *);
int NameEntry_IsState(void *, const char *); void NameEntry_SetDefaultNames(NameEntry *);
void Layout_ShowPartNamed(void *, const char *, int); void Layout_Update(void *); void PopupDialog_Update(void *); void ScrollBar_Update(void *);
void NameEntry_Close(void);
extern const char NameEntry_UpdateName_method[1], NameEntry_UpdateNick_method[1], s_select_base_add[1];
inline bool Done(F *f) { return f->done; }
void NameEntry_Update(NameEntry *s)
{
    NameEntry_CallState(((char *)&s->state), s);
    NameEntry_UpdateListScroll(s);
    NameEntry_UpdateTextColors(s);
    int show = 0;
    if (NameEntry_IsState(((char *)&s->state), NameEntry_UpdateName_method) || NameEntry_IsState(((char *)&s->state), NameEntry_UpdateNick_method)) {
        NameEntry_SetDefaultNames(s);
        if (s->layout.motion != 14)
            show = 1;
    }
    Layout_ShowPartNamed(((char *)&s->layout), s_select_base_add, show);
    Layout_Update(((char *)&s->layout));
    PopupDialog_Update(((char *)&s->dialog));
    ScrollBar_Update(((char *)&s->scrollBar));
    F *f = ((F *)&s->params);
    if (f->done)
        NameEntry_Close();
}
}
