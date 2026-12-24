#include "game/layout.h"
#include "game/name_entry.h"

union Color {
    int word;
    unsigned char rgba[4];
};

extern "C" {

extern const char NameEntry_UpdateName_method[1], NameEntry_UpdateNick_method[1], NameEntry_UpdateMessage_method[1],
    s_tab_add[1], s_select_add00[1], s_select_add01[1], s_tab_font00[1];
int NameEntry_IsState(void *, const char *);
void NameEntry_DrawTable(NameEntry *, int, void *);
Color Layout_GetPartColorNamed(Layout *, const char *);
void Layout_SetPartColorNamed(Layout *, const char *, Color);
const char *NameEntry_GetTabPart(NameEntry *, int);
void Layout_Draw(Layout *);
void PopupDialog_Draw(void *);
void ScrollBar_SetAlphaFromColor(void *, int);
void ScrollBar_Draw(void *);
void NameEntry_DrawGender(NameEntry *);
void NameEntry_DrawName(NameEntry *);
void NameEntry_DrawNick(NameEntry *);

inline void Tint(NameEntry *s, const char *part)
{
    Color c = Layout_GetPartColorNamed(&s->layout, part);
    c.rgba[0] = 0xD;
    c.rgba[1] = 0x30;
    c.rgba[2] = 0x48;
    Layout_SetPartColorNamed(&s->layout, part, c);
}

void NameEntry_Draw(NameEntry *entry)
{
    if (NameEntry_IsState(((char *)&entry->state), NameEntry_UpdateName_method) ||
        NameEntry_IsState(((char *)&entry->state), NameEntry_UpdateNick_method) ||
        NameEntry_IsState(((char *)&entry->state), NameEntry_UpdateMessage_method))
        NameEntry_DrawTable(entry, entry->tableOpen, (&entry->cursorOffset));
    Color un;
    un.word = 0;
    Color base = Layout_GetPartColorNamed(&entry->layout, s_tab_add);
    if (entry->column == 0) {
        Color a;
        a.word = -1;
        a.rgba[3] = base.rgba[3];
        Layout_SetPartColorNamed(&entry->layout, s_select_add00, a);
        Color b;
        b.word = 0;
        Layout_SetPartColorNamed(&entry->layout, s_select_add01, b);
    } else {
        Color b;
        b.word = 0;
        Layout_SetPartColorNamed(&entry->layout, s_select_add00, b);
        Color a;
        a.word = -1;
        a.rgba[3] = base.rgba[3];
        Layout_SetPartColorNamed(&entry->layout, s_select_add01, a);
    }
    const char *p1 = 0;
    if (entry->column == 0)
        p1 = NameEntry_GetTabPart(entry, entry->tab);
    if (p1)
        Tint(entry, p1);
    const char *part = NameEntry_GetTabPart(entry, entry->prevTab);
    if (part)
        Tint(entry, part);
    Layout_Draw(&entry->layout);
    PopupDialog_Draw(((char *)&entry->dialog));
    int cw = Layout_GetPartColorNamed(&entry->layout, s_tab_font00).word;
    ScrollBar_SetAlphaFromColor(((char *)&entry->scrollBar), cw);
    ScrollBar_Draw(((char *)&entry->scrollBar));
    NameEntry_DrawGender(entry);
    NameEntry_DrawName(entry);
    NameEntry_DrawNick(entry);
}
}
