struct Inner8E4 {
    char pad0[0x30];
    int f30;
    char pad34[0x1AC];
};
struct Script8E4 {
    int flags;
    char pad4[0x5C];
    int f60;
    int f64;
    char pad68[0x1C];
    int count;
    Inner8E4 *arr;
    char pad8C[0x48];
    Script8E4 *parent;
    char padD8[8];
};
struct Mgr8E4 {
    int f0;
    int f4;
    void *f8;
    Script8E4 *fC;
    int f10;
};
extern "C" struct {
    char pad0[0x8C];
    Mgr8E4 *f8C;
} D_08B5D290;
extern "C" void Script_Init(Script8E4 *);
extern "C" void *__vec_new(void *, int, int, void *);
extern "C" void *Mem_NewArray(int);
extern "C" void *memset(void *, int, int);
extern "C" void *memcpy(void *, const void *, int);
extern "C" void Script_LoadFile(Script8E4 *, void *);
extern "C" void Script_Update(Script8E4 *, int);
extern "C" int func_088E43D8(void *file, Mgr8E4 *mgr, int a2, int n) {
    Script8E4 *s;
    void *buf;
    int i;
    D_08B5D290.f8C = mgr;
    s = (Script8E4 *)__vec_new(0, n, sizeof(Script8E4), (void *)Script_Init);
    buf = Mem_NewArray(n * 4);
    memset(buf, 0, n * 4);
    mgr->f10 = 0;
    Script_LoadFile(s, file);
    for (i = 1; i < n; i++) {
        memcpy(&s[i], &s[0], sizeof(Script8E4));
        s[i].parent = &s[i];
    }
    Script_Update(&s[0], 0);
    s[0].f60 = 0;
    s[0].f64 = mgr->f10;
    for (i = 1; i < n; i++) {
        Script_Update(&s[i], 0);
        s[i].f60 = 0;
        s[i].f64 = s[0].f64;
        s[i].flags |= 2;
    }
    for (i = 0; i < n; i++) {
        int j;
        for (j = 0; j < s[i].count; j++) {
            s[i].arr[j].f30 = -1;
        }
    }
    mgr->f0 = a2;
    mgr->f8 = buf;
    mgr->fC = s;
    mgr->f4 = n;
    return 1;
}
