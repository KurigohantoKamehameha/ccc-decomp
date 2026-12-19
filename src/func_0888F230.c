typedef struct {
    float x, y;
} __attribute__((aligned(16))) CursorPosition;

typedef struct {
    char pad00[0xC0];
    char panel[0xD0];
    CursorPosition origin;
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

extern const char D_089B7FA8[1], D_089B7FB0[1];
extern int func_089A24BC(void *, const char *);
extern void *func_088054B8(void *, int);
extern void func_0887402C(void *, int);
extern void func_08873E34(void *, void *, int);
extern void func_089A2380(void *, int);
extern int func_088740EC(void *);
extern void func_089A2354(void *);

void func_0888F230(CursorScreen *s)
{
    int step = s->step;
    s->y = 0.0f;
    if (func_089A24BC(s->state, D_089B7FA8)) {
        if (!s->nextField) {
            s->x = (float)(s->first * 18);
        } else {
            int last = s->last;
            if (last >= 4) last = 3;
            s->x = (float)(last * 18 + 80);
        }
    } else if (func_089A24BC(s->state, D_089B7FB0) == 1) {
        s->x = (float)(s->nick * 18);
    }
    s->active = 1;
    switch (step) {
    case 0: {
        void *entry = func_088054B8(s->table, s->index);
        func_0887402C(s->panel, 1);
        func_08873E34(s->panel, entry, 0);
        CursorPosition origin;
        origin.x = 0.0f;
        origin.y = 0.0f;
        s->origin = origin;
        func_089A2380(s->state, 1);
        break;
    }
    case 1:
        if (!func_088740EC(s->panel)) func_089A2380(s->state, 2);
        break;
    case 2:
        func_089A2354(s->state);
        break;
    }
}
