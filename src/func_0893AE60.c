typedef struct Scr { char pad[0x44]; int owner; char pad2[0xD4 - 0x48]; void *parent; char pad3[0xE0 - 0xD8]; } Scr;
typedef struct Task { char d[0x1E0]; } Task;
typedef struct Mgr {
    char pad[0x44];
    void *vt;
    int cap;
    char pad4C[4];
    char script[0x44];
    int owner;
    int count;
    void **slots;
    char padA0[0xC8 - 0xA0];
    int nscr;
    Scr *scr;
    char padD0[4];
    int ntask;
    Task *task;
    char padDC[0x130 - 0xDC];
    char sub[1];
} Mgr;
extern char D_08A2D178[];
extern void List_Init(void *, int);
extern void Script_Init(void *);
extern void func_0893ADE4(void *);
extern void *__vec_new(void *, int, int, void *);
extern void *Mem_NewArray(unsigned int);
extern void *memset(void *, int, unsigned int);
extern void RenderTask_Clear(void *);
Mgr *func_0893AE60(Mgr *m, int count, int nscr, int ntask)
{
    int i;
    int j;
    List_Init(m, 0);
    m->vt = D_08A2D178;
    Script_Init(m->script);
    func_0893ADE4(m->sub);
    m->cap = 0x100;
    m->nscr = nscr;
    m->scr = __vec_new(0, nscr, sizeof(Scr), Script_Init);
    for (i = 0; i < m->nscr; i++) {
        m->scr[i].parent = m->script;
        m->scr[i].owner = m->owner;
    }
    m->count = count;
    m->slots = Mem_NewArray(m->count * 4);
    memset(m->slots, 0, m->count * 4);
    m->ntask = ntask;
    m->task = __vec_new(0, ntask, sizeof(Task), 0);
    for (j = 0; j < m->ntask; j++)
        RenderTask_Clear(&m->task[j]);
    return m;
}
