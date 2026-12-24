#include "game/vec.h"

typedef struct {
    char pad00[0xC0];
    char panel[0xD0];
    Vec2A origin;
    char pad1A0[0x104];
    void *table;
    char state[16];
    int step;
    char pad2BC[0x34];
    float x, y;
    char pad2F8[0x30];
    int first, last, nick, index;
    char pad338[8];
    unsigned char nextField, active;
} CursorScreen;

extern const char NameEntry_UpdateName_method[1], NameEntry_UpdateNick_method[1];
extern int NameEntry_IsPrevState(void *, const char *);
extern void *StringList_Find(void *, int);
extern void PopupDialog_SetMode(void *, int);
extern void PopupDialog_SetText(void *, void *, int);
extern void NameEntry_SetPhase(void *, int);
extern int PopupDialog_IsOpen(void *);
extern void NameEntry_RestoreState(void *);

void NameEntry_UpdateMessage(CursorScreen *s)
{
    int step = s->step;
    s->y = 0.0f;
    if (NameEntry_IsPrevState(s->state, NameEntry_UpdateName_method)) {
        if (!s->nextField) {
            s->x = (float)(s->first * 18);
        } else {
            int last = s->last;
            if (last >= 4) last = 3;
            s->x = (float)(last * 18 + 80);
        }
    } else if (NameEntry_IsPrevState(s->state, NameEntry_UpdateNick_method) == 1) {
        s->x = (float)(s->nick * 18);
    }
    s->active = 1;
    switch (step) {
    case 0: {
        void *entry = StringList_Find(s->table, s->index);
        PopupDialog_SetMode(s->panel, 1);
        PopupDialog_SetText(s->panel, entry, 0);
        Vec2A origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        s->origin = origin;
        NameEntry_SetPhase(s->state, 1);
        break;
    }
    case 1:
        if (!PopupDialog_IsOpen(s->panel)) NameEntry_SetPhase(s->state, 2);
        break;
    case 2:
        NameEntry_RestoreState(s->state);
        break;
    }
}
