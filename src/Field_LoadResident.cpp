extern "C" {
struct Rec {
    int type;
    char name[0x3C];
};

struct Pak {
    int count;
    int f04;
    int f08;
    int f0C;
    Rec recs[1];
};

struct Res {
    int id;
    void *data;
    Res() : id(-1), data(0) {}
};

struct Snd {
    int id;
    Snd() : id(-1) {}
    void Load(int);
};

struct RVec {
    int n;
    Res **items;
};

struct SVec {
    int n;
    Snd **items;
};

struct Pair {
    const char *name;
    int id;
};

struct Bg {
    char pad00[0x1AC];
    int kind;
};

extern Pak *D_08A2B610;
extern RVec D_08B6CE30;
extern SVec D_08B6CE38;
extern void *g_Sound;
extern const char D_08A20288[];
extern const char D_08A202AC[];
extern const char D_08A202D0[];
extern const char D_08A202E0[];

Bg *BgField_Get(void);
void *memset(void *, int, unsigned int);
int sprintf(char *, const char *, ...);
void *File_Load(const char *, int, int, int, int, int);
void *Mem_New(unsigned int);
void *Mem_NewArray(unsigned int);
int strcmp(const char *, const char *);
void Sound_LoadBank(void *, int);
void EffectSystem_AddPack(void *, int, int);
}

inline void *operator new(unsigned int n) {
    return Mem_New(n);
}

inline void *operator new[](unsigned int n) {
    return Mem_NewArray(n);
}

inline void Snd::Load(int k) {
    Sound_LoadBank(g_Sound, k);
    id = k;
}

inline int FindBank(const char *name) {
    Pair tab[2];
    tab[0].name = D_08A202D0;
    tab[0].id = 0x3E;
    tab[1].name = D_08A202E0;
    tab[1].id = 5;
    int id = -1;
    for (unsigned int i = 0; i < 2; i++) {
        if (!strcmp(tab[i].name, name)) {
            id = tab[i].id;
            break;
        }
    }
    return id;
}

extern "C" void Field_LoadResident(void) {
    Bg *f = BgField_Get();
    if (!f) return;
    char path[0x100];
    int kind = f->kind;
    memset(path, 0, 0xFF);
    if (kind == 1) {
        sprintf(path, D_08A20288);
    } else {
        sprintf(path, D_08A202AC);
    }
    D_08A2B610 = (Pak *)File_Load(path, 0, 0, -1, 0, 0);
    if (!D_08A2B610) return;
    Rec *recs = D_08A2B610->recs;
    Rec *r = recs;
    for (int i = 0; i < D_08A2B610->count; i++, r++) {
        if (!r) continue;
        switch (r->type) {
        case 2:
            D_08B6CE38.n++;
            break;
        case 0:
            D_08B6CE30.n++;
            break;
        }
    }
    r = recs;
    if (D_08B6CE38.n > 0) {
        D_08B6CE38.items = new Snd *[D_08B6CE38.n];
        memset(D_08B6CE38.items, 0, D_08B6CE38.n * 4);
    }
    if (D_08B6CE30.n > 0) {
        D_08B6CE30.items = new Res *[D_08B6CE30.n];
        memset(D_08B6CE30.items, 0, D_08B6CE30.n * 4);
    }
    int ia = 0, ib = 0;
    for (int i = 0; i < D_08A2B610->count; i++, r++) {
        if (!r) continue;
        switch (r->type) {
        case 2: {
            Snd *s = new Snd;
            if (s) {
                s->Load(FindBank(r->name));
                D_08B6CE38.items[ib] = s;
                ib++;
            }
            break;
        }
        case 0:
            D_08B6CE30.items[ia] = new Res;
            D_08B6CE30.items[ia]->data = File_Load(r->name, 0, 0, -1, 0, 0);
            EffectSystem_AddPack(D_08B6CE30.items[ia]->data, 1, 0);
            ia++;
            break;
        }
    }
}
