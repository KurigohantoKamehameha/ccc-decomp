#ifdef __cplusplus
extern "C" {
#endif
typedef struct __attribute__((aligned(16))) M4 { float m[4][4]; } M4;
typedef struct __attribute__((aligned(16))) V4 { float x, y, z, w; } V4;
typedef struct Head { short flags; int n; } Head;
typedef struct Entry { int id; Head *head; } Entry;
typedef struct Pack { void *p0; int id; int n; Entry *items; } Pack;
typedef struct Part { int flags; char p4[0x24]; int f28, f2C; char p30[0x184 - 0x30]; int f184; char p188[0x1E0 - 0x188]; } Part;
typedef struct Model { char p0[0x84]; int n; Part *parts; } Model;
typedef struct Key { int f0; float x, y, sx, sy, rx, ry, rz; int f20, f24, f28, f2C, flags; } Key;
typedef struct Obj { int flags; Model *model; Key *keys; Entry *cur; int pack, id, n; int *packs; int time, f24, f28, f2C, f30, p34[3]; M4 mat; } Obj;
Pack *func_088E57B0(int);
Entry *func_088E5800(int, int);
int func_088E5E60(Obj *, Key *, Head *, int, int, int);
void Vfpu_Mat4Identity(M4 *);
void Vfpu_Mat4Mul(M4 *, const M4 *, const M4 *);
void sceVfpuMatrix4RotX(M4 *, const M4 *, float);
void sceVfpuMatrix4RotY(M4 *, const M4 *, float);
void sceVfpuMatrix4RotZ(M4 *, const M4 *, float);
void func_08998CAC(M4 *, const M4 *, const V4 *);
void *memcpy(void *, const void *, unsigned int);
static inline void Apply4(Obj *o, Part *p, Key *k, Head *h, int i, int t) { if (func_088E5E60(o, &k[i], h, i, t, 0)) { p->f28 = o->keys[i].f24; p->f2C = o->keys[i].f20; p->f184 = o->keys[i].f28; } }
Entry *func_088E6984(Obj *o, int pack, int id, int frame) {
    Model *m = o->model;
    Entry *e = 0;
    int i, j;
    if (pack == -1) {
        for (i = 0; i < o->n; i++) {
            Pack *p = func_088E57B0(o->packs[i]);
            if (p) for (j = 0; j < p->n; j++) if (p->items[j].id == id) { e = &p->items[j]; break; }
        }
    } else e = func_088E5800(o->packs[pack], id);
    if (e) {
        if (o->flags & 4) {
            M4 a, b;
            Vfpu_Mat4Identity(&a);
            if (o->cur) {
                V4 v; M4 s;
                sceVfpuMatrix4RotY(&a, &a, o->keys->ry * 0.017453292f);
                sceVfpuMatrix4RotX(&a, &a, o->keys->rx * 0.017453292f);
                sceVfpuMatrix4RotZ(&a, &a, o->keys->rz * 0.017453292f);
                v.x = o->keys->x; v.y = o->keys->y; v.z = 0.0f; v.w = 1.0f;
                func_08998CAC(&a, &a, &v);
                v.x = o->keys->sx / 100.0f + 1.0f; v.y = o->keys->sy / 100.0f + 1.0f; v.z = 1.0f; v.w = 1.0f;
                Vfpu_Mat4Identity(&s);
                s.m[0][0] = v.x; s.m[1][1] = v.y; s.m[2][2] = v.z;
                Vfpu_Mat4Mul(&a, &a, &s);
            }
            memcpy(&b, &o->mat, sizeof(M4));
            Vfpu_Mat4Mul(&b, &b, &a);
            memcpy(&o->mat, &b, sizeof(M4));
        }
        o->cur = e;
        o->id = id; o->time = frame << 8; o->pack = pack; o->f2C = -1; o->f30 = 0;
        if (o->cur) for (i = 0; i < m->n; i++) {
            Part *p = &m->parts[i];
            if (p->flags & 1) {
                if (o->cur->head->flags & 2) Apply4(o, p, o->keys, o->cur->head, i, o->time); else Apply4(o, p, o->keys, o->cur->head, i, o->time);
                o->keys[i].flags |= 0x10000;
            }
        }
    }
    o->flags &= ~2;
    return o->cur;
}
#ifdef __cplusplus
}
#endif
