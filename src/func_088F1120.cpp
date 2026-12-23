extern "C" {
struct Img;
struct Pal;
struct Item { int type; int w, h, hw, hh; Img *img; };
struct Set { int f0; int count; Item *items; void *data; };
struct RecA { short f0, f2; unsigned short w, h; int f8; int size; char *data; int flags; Pal *pal; int f1C; };
struct RecB { unsigned short fmt, n; int size; int f8; char *data; };
struct Pal { int a[4]; char *data; };
struct Img { int na, nb; RecA *a; RecB *b; RecA recs[1]; };
extern int D_08A2B958;
void *func_088E1AAC(unsigned, int);
void *func_0898854C(char *, int, int, Item *(*)(Item *), int);
void *__vec_new(void *, int, int, Item *(*)(Item *));
Item *func_088F0594(Item *);
void *func_088EFFC0(const char *, int, int, int, int, int, unsigned char);
int func_088F00D8(void *);
Img *func_088F0138(void *, int);
void func_088F1588(void *, int, int, int);
}

inline Item *NewItems(int n) {
    Item *r = 0;
    int s = n;
    void *p = func_088E1AAC(s * sizeof(Item) + D_08A2B958, 1);
    if (p) r = (Item *)func_0898854C((char *)p + D_08A2B958, s, sizeof(Item), func_088F0594, 0);
    return r;
}

extern "C" Set *func_088F1120(const char *name, Set *set, unsigned char tmp) {
    void *buf;
    int n, i, j;
    if (tmp) buf = func_088EFFC0(name, 0, 0, -1, 0, 0, tmp);
    else buf = func_088EFFC0(name, 0, 0, -1, 0, 0, 0);
    if (!buf) return 0;
    n = func_088F00D8(buf);
    if (tmp) set->items = NewItems(n);
    else set->items = (Item *)__vec_new(0, n, sizeof(Item), func_088F0594);
    for (i = 0; i < n; i++) {
        Img *m = func_088F0138(buf, i);
        if (m) {
            RecA *a = m->recs;
            char *p = (char *)(a + m->na);
            for (j = 0; j < m->na; j++) {
                a[j].data = p;
                p += a[j].size;
            }
            RecB *b = (RecB *)p;
            p = (char *)(b + m->nb);
            for (int r = 0; r < m->nb; r++) {
                b[r].data = p;
                p += b[r].size;
            }
            if (a->flags & 1) {
                Pal *q = (Pal *)p;
                p += sizeof(Pal);
                q->data = p;
                a->pal = q;
            }
            int k = 0;
            short *c = 0;
            int e = 0;
            switch (b->fmt) {
            case 3: {
                unsigned char *d = (unsigned char *)b->data;
                e = b->n;
                for (j = 0; j < e; j++, d += 4, e = b->n) {
                    if (d[0] == 0 && d[1] == 0xFF && d[2] == 0) *(int *)d = 0;
                }
                break;
            }
            case 1:
                c = (short *)b->data;
                e = b->n;
                for (k = 0; k < e; c++, k++, e = b->n) {
                    if ((unsigned short)*c == 0x83E0) *c = 0;
                }
                break;
            case 0:
                c = (short *)b->data;
                for (k = 0; k < b->n; c++, k++) {
                    if ((unsigned short)*c == 0x7E0) *c = 0;
                }
                break;
            case 2: {
                int q;
                e = b->n;
                short *s = (short *)b->data;
                for (q = 0; q < e; q++, s++, e = b->n) {
                    if ((unsigned short)*s == 0xF0F0) *s = 0;
                }
                break;
            }
            }
            func_088F1588(b, 0, 0xFF, 0);
            m->a = a;
            m->b = b;
            set->items[i].w = m->a->w;
            set->items[i].h = m->a->h;
            set->items[i].hw = set->items[i].w >> 1;
            set->items[i].hh = set->items[i].h >> 1;
            set->items[i].type = 4;
            set->items[i].img = m;
        }
    }
    set->count = n;
    set->data = buf;
    set->f0 = -1;
    return set;
}
