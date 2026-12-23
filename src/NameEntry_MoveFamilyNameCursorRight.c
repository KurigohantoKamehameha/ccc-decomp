#include "game/funcs.h"
typedef struct { int index; char a[12], b[12], c[12]; unsigned char x,y; } Request;
typedef struct {
    char pad[0x2A8]; char state[0x14]; Request request;
    char gap2E8[0x40]; int first,last,nick; char gap334[0xC]; unsigned char nextField;
} Screen;
extern void NameEntry_SetParam(void *, Request *);
void NameEntry_MoveFamilyNameCursorRight(Screen *s)
{
    int next = s->first + 1;
    if (next == 4) s->nextField = 1;
    else if (next >= 5) return;
    {
        Request r;
        int i;
        Se_Play(10);
        r.index = s->request.index;
        for (i = 0; i < 12; ++i)
            r.a[i] = s->request.a[i];
        for (i = 0; i < 12; ++i)
            r.b[i] = s->request.b[i];
        for (i = 0; i < 12; ++i)
            r.c[i] = s->request.c[i];
        r.x = s->request.x;
        r.y = s->request.y;
        ++s->first;
        NameEntry_SetParam(s->state, &r);
    }
}
