extern "C" {
struct Sub10 {
    char pad0[0xA];
    unsigned short f0A;
    unsigned short f0C;
    unsigned short f0E;
};
struct Sub20 {
    float f00;
    float f04;
    float w;
    float h;
};
struct Obj4EF {
    int f00;
    int f04;
    void *f08;
    char pad0C[0x1C];
    void *f28;
};
struct Vert20 {
    float u, v, x, y, z;
};
struct Quad {
    struct Vert20 v[4];
};
struct Vec3 {
    float x, y, z;
};
struct Global4EF {
    char pad0[0x38C];
    float f38C;
};
struct Mtx4 {
    float m[16];
};
extern struct Global4EF D_08AF08FC;
void *func_089441FC(void *, int, int);
void Vfpu_Mat4Identity(struct Mtx4 *);
void sceVfpuMatrix4RotZ(struct Mtx4 *, struct Mtx4 *, float);
void sceKernelDcacheWritebackRange(void *, int);
void func_0894EF4C(struct Quad *a0, unsigned int *a1, int a2, struct Vec3 *a3, struct Obj4EF *t0) {
    int i;
    float half = 0.5f;
    i = 0;
    if (i < a2) {
        struct Global4EF *d = &D_08AF08FC;
        unsigned int *c = a1;
        struct Quad *q = a0;
        struct Vec3 *w = a3;
        do {
            struct Sub10 *p10 = (struct Sub10 *)func_089441FC(t0->f28, 0x10, i);
            struct Sub20 *p20 = (struct Sub20 *)func_089441FC(t0->f08, 0x20, i);
            float hw = half * p20->w;
            float hh = half * p20->h;
            struct Mtx4 m;
            unsigned int col;
            Vfpu_Mat4Identity(&m);
            sceVfpuMatrix4RotZ(&m, &m, d->f38C);
            col = (p10->f0A << 8) | p10->f0E;
            col |= (p10->f0E << 24);
            col |= (p10->f0C << 16);
            *c = col;
            q->v[0].u = 0.0f;
            q->v[0].v = 0.0f;
            q->v[0].x = w->x - hw;
            q->v[0].y = w->y - hh;
            q->v[0].z = 0.0f;
            q->v[1].u = 0.0f;
            q->v[1].v = 1.0f;
            q->v[1].x = w->x - hw;
            q->v[1].y = w->y + hh;
            q->v[1].z = 0.0f;
            q->v[2].u = 1.0f;
            q->v[2].v = 0.0f;
            q->v[2].x = w->x + hw;
            q->v[2].y = w->y - hh;
            q->v[2].z = 0.0f;
            q->v[3].u = 1.0f;
            q->v[3].v = 1.0f;
            q->v[3].x = w->x + hw;
            q->v[3].y = w->y + hh;
            q->v[3].z = 0.0f;
            sceKernelDcacheWritebackRange(a0[i].v, 0x50);
            c++;
            w++;
            q++;
            i++;
        } while (i < a2);
    }
}
}
