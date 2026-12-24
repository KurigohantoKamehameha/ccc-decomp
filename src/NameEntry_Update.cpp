#include "game/layout.h"

extern "C" {
struct F { char p[0x29]; unsigned char done; bool Done() { return done; } };
struct S { char p0[0x60]; char a[8]; int cur; char p6c[0x54]; char c0[0x130]; char f1F0[0xB8]; char f2A8[0x14]; F f2BC; };
void NameEntry_CallState(void *, S *); void NameEntry_UpdateListScroll(S *); void NameEntry_UpdateTextColors(S *);
int NameEntry_IsState(void *, const char *); void NameEntry_SetDefaultNames(S *);
void Layout_ShowPartNamed(void *, const char *, int); void Layout_Update(void *); void PopupDialog_Update(void *); void ScrollBar_Update(void *);
void NameEntry_Close(void);
extern const char NameEntry_UpdateName_method[1], NameEntry_UpdateNick_method[1], s_select_base_add[1];
inline bool Done(F *f) { return f->done; }
void NameEntry_Update(S *s)
{
    NameEntry_CallState(s->f2A8, s);
    NameEntry_UpdateListScroll(s);
    NameEntry_UpdateTextColors(s);
    int show = 0;
    if (NameEntry_IsState(s->f2A8, NameEntry_UpdateName_method) || NameEntry_IsState(s->f2A8, NameEntry_UpdateNick_method)) {
        NameEntry_SetDefaultNames(s);
        if (s->cur != 14)
            show = 1;
    }
    Layout_ShowPartNamed(s->a, s_select_base_add, show);
    Layout_Update(s->a);
    PopupDialog_Update(s->c0);
    ScrollBar_Update(s->f1F0);
    F *f = &s->f2BC;
    if (f->done)
        NameEntry_Close();
}
}
