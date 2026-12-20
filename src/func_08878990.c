typedef struct { unsigned char index, active; } Request;
typedef struct { char *name; int id; } Pair;
typedef struct {
    char pad[0x50], layout[0x60], seq[0x10];
    int state;
    Request request;
    char gap[10];
    int mode;
} State;
extern char D_089B531C[1], D_089B5324[1], D_089B532C[1], D_089B5334[1], D_089B52B8[1];
extern void Layout_Setup(void *, int, int, int, void *, int);
extern void Layout_SetPartNamed(void *, char *, int);
extern void func_088B81F8(void *, int);
extern void func_08878C80(State *);
extern void func_089A0A3C(void *, int);
extern int Layout_IsMotionEnd(void *);
extern void func_089A0A44(void *, Request *, int);
extern void func_089A09FC(void *, char *, void *);

static inline int ReadStep(const State *s, Request *request)
{
    request->index = s->request.index;
    request->active = s->request.active;
    return s->state;
}

void func_08878990(State *s)
{
    Request request;
    switch (ReadStep(s, &request)) {
    case 0: {
        void *layout = s->layout;
        Layout_Setup(layout, 0x438, 0x438, 0x134, 0, 1);
        func_088B81F8(layout, s->mode);
        Pair entries[4];
        entries[0].name = D_089B531C;
        entries[0].id = 0x134000C;
        entries[1].name = D_089B5324;
        entries[1].id = 0x134000C;
        entries[2].name = D_089B532C;
        entries[2].id = 0x134000C;
        entries[3].name = D_089B5334;
        entries[3].id = 0x134000C;
        unsigned int i = 0;
        do {
            Layout_SetPartNamed(layout, entries[i].name, entries[i].id);
            ++i;
        } while (i < 4);
        func_08878C80(s);
        func_089A0A3C(s->seq, 1);
        break;
    }
    case 1:
        if (Layout_IsMotionEnd(s->layout)) {
            Request next;
            next.index = s->request.index;
            int active = 1;
            Request *out = &next;
            next.active = active;
            func_089A0A44(s->seq, out, active);
            func_089A09FC(s->seq, D_089B52B8, 0);
        }
        break;
    }
}
