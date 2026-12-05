typedef struct { int index; char a[12], b[12], c[12]; unsigned char x,y; } Request;
typedef struct {
    char pad[0x2A8]; char state[0x14]; Request request;
    char gap2E8[0x44]; int last,nick;
} Screen;
extern void Se_Play(int);
extern void func_089A2388(void *, Request *);
void NameEntry_MoveLastNameCursor(Screen *s)
{
    if (s->last + 1 < 4) {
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
        ++s->last;
        func_089A2388(s->state, &r);
    }
}
