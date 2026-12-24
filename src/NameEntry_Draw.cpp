#include "game/layout.h"

union Color { int word; unsigned char rgba[4]; };
extern "C" {
struct S { char p[0x60]; Layout lay; char popup[0x130]; char field[0xB8]; char seq[0x48]; char f2F0[0x20]; int mode, tab, f318, cur; char q[0x21]; unsigned char f341; };
extern const char NameEntry_UpdateName_method[1], NameEntry_UpdateNick_method[1], NameEntry_UpdateMessage_method[1], s_tab_add[1], s_select_add00[1], s_select_add01[1], s_tab_font00[1];
int NameEntry_IsState(void *, const char *);
void NameEntry_DrawTable(S *, int, void *);
Color Layout_GetPartColorNamed(Layout *, const char *);
void Layout_SetPartColorNamed(Layout *, const char *, Color);
const char *NameEntry_GetTabPart(S *, int);
void Layout_Draw(Layout *);
void PopupDialog_Draw(void *);
void ScrollBar_SetAlphaFromColor(void *, int);
void ScrollBar_Draw(void *);
void NameEntry_DrawGender(S *);
void NameEntry_DrawName(S *);
void NameEntry_DrawNick(S *);
inline void Tint(S *s, const char *part) {
        Color c = Layout_GetPartColorNamed(&s->lay, part);
        c.rgba[0] = 0xD;
        c.rgba[1] = 0x30;
        c.rgba[2] = 0x48;
        Layout_SetPartColorNamed(&s->lay, part, c);
}
void NameEntry_Draw(S *s)
{
    if (NameEntry_IsState(s->seq, NameEntry_UpdateName_method) || NameEntry_IsState(s->seq, NameEntry_UpdateNick_method) || NameEntry_IsState(s->seq, NameEntry_UpdateMessage_method))
        NameEntry_DrawTable(s, s->f341, s->f2F0);
    Color un;
    un.word = 0;
    Color base = Layout_GetPartColorNamed(&s->lay, s_tab_add);
    if (s->mode == 0) {
        Color a;
        a.word = -1;
        a.rgba[3] = base.rgba[3];
        Layout_SetPartColorNamed(&s->lay, s_select_add00, a);
        Color b;
        b.word = 0;
        Layout_SetPartColorNamed(&s->lay, s_select_add01, b);
    } else {
        Color b;
        b.word = 0;
        Layout_SetPartColorNamed(&s->lay, s_select_add00, b);
        Color a;
        a.word = -1;
        a.rgba[3] = base.rgba[3];
        Layout_SetPartColorNamed(&s->lay, s_select_add01, a);
    }
    const char *p1 = 0;
    if (s->mode == 0)
        p1 = NameEntry_GetTabPart(s, s->tab);
    if (p1)
        Tint(s, p1);
    const char *part = NameEntry_GetTabPart(s, s->cur);
    if (part)
        Tint(s, part);
    Layout_Draw(&s->lay);
    PopupDialog_Draw(s->popup);
    int cw = Layout_GetPartColorNamed(&s->lay, s_tab_font00).word;
    ScrollBar_SetAlphaFromColor(s->field, cw);
    ScrollBar_Draw(s->field);
    NameEntry_DrawGender(s);
    NameEntry_DrawName(s);
    NameEntry_DrawNick(s);
}
}
