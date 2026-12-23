struct CmdBuf {
    unsigned int *cur;
};
struct Entry28 {
    int f00;
    int idx;
    int f08;
    int f0C;
};
struct Entry1C {
    char pad0[0x20];
    int count;
    int f24;
    struct Entry28 *f28;
    char pad2C[0xC];
};
struct Sub04 {
    char pad0[0x18];
    int count;
    struct Entry1C *f1C;
};
struct Entry204 {
    void *dl;
    int f04;
    int f08;
    int f0C;
};
struct Entry210 {
    int f00;
    int f04;
    int f08;
    int f0C;
};
struct Obj901 {
    int f00;
    struct Sub04 *f04;
    char pad08[0x38];
    float f40[16];
    char pad80[0x184];
    struct Entry204 *f204;
    int f208;
    int f20C;
    struct Entry210 *f210;
};
extern struct CmdBuf *g_RenderQueue;
void RenderQueue_Select(int);
void sceVfpuMemcpy(void *, void *, int);
void sceGuSetMatrix(int, void *);
void func_08996744(int);
void sceGuCallList(void *);
void Model_QueueDraw(struct Obj901 *a0) {
    int i;
    unsigned int *p;
    RenderQueue_Select(1);
    p = g_RenderQueue->cur;
    *p = 0x12;
    sceVfpuMemcpy(p + 4, a0->f40, 0x40);
    g_RenderQueue->cur += 0x14;
    *g_RenderQueue->cur = 0;
    sceGuSetMatrix(2, a0->f40);
    func_08996744(0);
    for (i = 0; i < a0->f04->count; i++) {
        struct Entry1C *sub = &a0->f04->f1C[i];
        int j;
        int flag = 0;
        void *dl;
        for (j = 0; j < sub->count; j++) { struct Entry28 *e = &sub->f28[j]; if (e->idx != -1 && (a0->f210[e->idx].f04 & 3)) { flag = 1; break; } }
        dl = a0->f204[i].dl;
        if (flag) {
            unsigned int *q = g_RenderQueue->cur;
            q[0] = 0x1E;
            q[1] = (unsigned int)dl;
            g_RenderQueue->cur += 2;
            *g_RenderQueue->cur = 0;
        } else {
            sceGuCallList(dl);
        }
    }
    *g_RenderQueue->cur = 0x13;
    g_RenderQueue->cur += 1;
    *g_RenderQueue->cur = 0;
}
