#include "game/funcs.h"
typedef struct { int index; char a[12], b[12], c[12]; unsigned char x,y; } Request;
typedef struct {
    char pad[0x2A8]; char state[0x14]; Request request;
    char gap2E8[0x44]; int last,nick;
} Screen;
extern void NameEntry_SetParam(void *, Request *);
void NameEntry_MoveGivenNameCursorRight(Screen *screen)
{
    if (screen->last + 1 < 4) {
        Request r;
        int i;
        Se_Play(10);
        r.index = screen->request.index;
        for (i = 0; i < 12; ++i)
            r.a[i] = screen->request.a[i];
        for (i = 0; i < 12; ++i)
            r.b[i] = screen->request.b[i];
        for (i = 0; i < 12; ++i)
            r.c[i] = screen->request.c[i];
        r.x = screen->request.x;
        r.y = screen->request.y;
        ++screen->last;
        NameEntry_SetParam(screen->state, &r);
    }
}
