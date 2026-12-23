typedef struct { int index; char a[12], b[12], c[12]; unsigned char x,y; } Request;
typedef struct {
    char pad[0x2A8]; char state[0x14]; Request request;
    char gap2E8[0x44]; int last,nick;
} Screen;
extern void Se_Play(int);
extern void NameEntry_SetParam(void *, Request *);
void NameEntry_WriteGivenNameChar(Screen *s, const char *ch)
{
    Request r;
    int i;
    if (!ch)
        return;
    Se_Play(8);
    int next = s->last + 1;
    if (next >= 5) {
        Request full;
        full.index = s->request.index;
        for (i = 0; i < 12; ++i)
            full.a[i] = s->request.a[i];
        for (i = 0; i < 12; ++i)
            full.b[i] = s->request.b[i];
        for (i = 0; i < 12; ++i)
            full.c[i] = s->request.c[i];
        full.x = s->request.x;
        full.y = s->request.y;
        char lead = ch[0], trail = ch[1];
        int offset = 3;
        offset *= 2;
        Request *fullPtr = &full;
        full.a[offset] = lead;
        full.a[offset + 1] = trail;
        NameEntry_SetParam(s->state, fullPtr);
        return;
    }
    r.index = s->request.index;
    for (i = 0; i < 12; ++i)
        r.a[i] = s->request.a[i];
    for (i = 0; i < 12; ++i)
        r.b[i] = s->request.b[i];
    for (i = 0; i < 12; ++i)
        r.c[i] = s->request.c[i];
    r.x = s->request.x;
    r.y = s->request.y;
    char lead = ch[0], trail = ch[1];
    r.a[2 * s->last] = lead;
    r.a[2 * s->last + 1] = trail;
    s->last = next;
    NameEntry_SetParam(s->state, &r);
}
