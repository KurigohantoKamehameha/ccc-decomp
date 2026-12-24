typedef struct { int index; char a[12], b[12], c[12]; unsigned char x,y; } Request;
typedef struct {
    char pad[0x2A8]; char state[0x14]; Request request;
    char gap2E8[0x44]; int last,nick;
} Screen;
extern void Se_Play(int);
extern void NameEntry_SetParam(void *, Request *);
void NameEntry_WriteNickChar(Screen *screen, const char *ch)
{
    Request r;
    int i;
    if (!ch)
        return;
    Se_Play(8);
    int next = screen->nick + 1;
    int offset = 6;
    if (next >= 5) {
        Request full;
        full.index = screen->request.index;
        for (i = 0; i < 12; ++i)
            full.a[i] = screen->request.a[i];
        for (i = 0; i < 12; ++i)
            full.b[i] = screen->request.b[i];
        for (i = 0; i < 12; ++i)
            full.c[i] = screen->request.c[i];
        full.x = screen->request.x;
        full.y = screen->request.y;
        char lead = ch[0], trail = ch[1];
        Request *fullPtr = &full;
        full.c[offset] = lead;
        full.c[1 + offset] = trail;
        NameEntry_SetParam(screen->state, fullPtr);
        return;
    }
    r.index = screen->request.index;
    for (i = 0; i < 12; ++i)
        r.a[i] = screen->request.a[i];
    for (i = 0; i < 12; ++i)
        r.b[i] = screen->request.b[i];
    for (i = 0; i < 12; ++i)
        r.c[i] = screen->request.c[i];
    r.x = screen->request.x;
    r.y = screen->request.y;
    char lead = ch[0], trail = ch[1];
    r.c[2 * screen->nick] = lead;
    r.c[2 * screen->nick + 1] = trail;
    screen->nick = next;
    NameEntry_SetParam(screen->state, &r);
}
