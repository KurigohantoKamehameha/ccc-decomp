typedef struct Mat4 { float m[16]; } Mat4;
typedef struct Owner { char pad[0x50]; void *buf; char pad54[0x84 - 0x54]; int cap; } Owner;
typedef struct Src { int f0; int f4; void *buf; } Src;
typedef struct Pool {
    unsigned int flags;
    Owner *owner;
    void *buf;
    int fC;
    int f10;
    int f14;
    int n;
    int *slots;
    int f20;
    int f24;
    float scale;
    int f2C;
    int f30;
    char pad34[0x40 - 0x34];
    Mat4 mtx;
    char pad80[0xC0 - 0x80];
    int fC0;
    char padC4[0xD0 - 0xC4];
} Pool;
void *Mem_New(unsigned int);
void *Mem_NewArray(unsigned int);
void *memset(void *, int, unsigned int);
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Mat4Identity(Mat4 *);

Pool *func_088E5858(int n, Owner *owner, int cap, unsigned int flags, Src *src)
{
    Owner *ow = owner;
    Pool *r = 0;
    Pool *p;
    int i;
    Mat4 m;
    p = Mem_New(sizeof(Pool));
    if (p)
        r = p;
    p = r;
    if (cap == -1)
        cap = ow->cap;
    p->flags = flags;
    p->owner = owner;
    if (!(flags & 0x10)) {
        unsigned int size = cap * 0x34;
        p->buf = Mem_NewArray(size);
        memset(p->buf, 0, size);
        ow->buf = p->buf;
    } else {
        p->buf = src->buf;
    }
    p->slots = Mem_NewArray(n * 4);
    p->n = n;
    for (i = 0; i < n; i++)
        p->slots[i] = -1;
    p->f24 = 0x100;
    p->f14 = 0;
    p->f10 = 0;
    p->f20 = 0;
    p->scale = 1.0f;
    p->fC = 0;
    p->f2C = -1;
    p->f30 = 0;
    p->fC0 = 0;
    Vfpu_Mat4Identity(&m);
    memcpy(&p->mtx, &m, sizeof(m));
    return r;
}
