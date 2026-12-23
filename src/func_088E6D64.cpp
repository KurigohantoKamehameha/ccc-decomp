extern "C" {
typedef struct __attribute__((aligned(16))) M4 { float m[4][4]; } M4;
typedef struct Head { short flags; int n, length; } Head;
typedef struct Entry { int id; Head *head; } Entry;
typedef struct Part { int flags; char p4[0x24]; int f28, f2C; char p30[0x184 - 0x30]; int f184; char p188[0x1A0 - 0x188]; M4 mat; } Part;
typedef struct Model { char p0[0x84]; int n; Part *parts; } Model;
typedef struct Key { int f0; float x, y, sx, sy, rx, ry, rz; int f20, f24, f28, f2C, flags; } Key;
typedef struct Obj { int flags; Model *model; Key *keys; Entry *cur; int pack, id, n; int *packs; int time, step, f28, f2C, extra, p34[3]; M4 mat; } Obj;
int func_088E5E60(Obj *, Key *, Head *, int, int, int);
void Vfpu_Mat4Mul(M4 *, const M4 *, const M4 *);
void *memcpy(void *, const void *, unsigned int);
static inline void Apply(Obj *o, Part *p, Head *h, int i, int t, Key *k)
{
    if (func_088E5E60(o, &k[i], h, i, t, 0)) {
        p->f28 = o->keys[i].f24;
        p->f2C = o->keys[i].f20;
        p->f184 = o->keys[i].f28;
    }
}
void func_088E6D64(Obj *o)
{
    Model *m = o->model;
    M4 a;
    int i;
    if (!o->cur) return;
    if (o->flags & 0x20) {
        o->time -= o->step;
        o->flags &= ~0x40;
        if (o->time <= 0) {
            if (o->flags & 1) {
                o->time = (o->cur->head->length + o->extra) << 8;
                if (o->flags & 4) {
                    memcpy(&a, &o->mat, sizeof(M4));
                    Vfpu_Mat4Mul(&a, &a, &m->parts->mat);
                    memcpy(&o->mat, &a, sizeof(M4));
                }
                o->flags |= 0x40;
            } else {
                o->time = 0;
                o->flags |= 2;
            }
        }
    } else {
        int end;
        o->time += o->step;
        o->flags &= ~0x40;
        end = (o->cur->head->length + o->extra) << 8;
        if (o->time >= end) {
            if (o->flags & 1) {
                o->time = 0;
                if (o->flags & 4) {
                    memcpy(&a, &o->mat, sizeof(M4));
                    Vfpu_Mat4Mul(&a, &a, &m->parts->mat);
                    memcpy(&o->mat, &a, sizeof(M4));
                }
                o->flags |= 0x40;
            } else {
                o->time = end;
                o->flags |= 2;
            }
        }
    }
    for (i = 0; i < m->n; i++) {
        Part *p = &m->parts[i];
        if (p->flags & 1) {
            if (o->cur->head->flags & 2) Apply(o, p, o->cur->head, i, o->time, o->keys);
            else Apply(o, p, o->cur->head, i, o->time, o->keys);
        }
    }
}
}
