struct V3 { float x, y, z; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct __attribute__((aligned(16))) M4 { float m[4][4]; };
struct Bones;
struct Model;
struct Img { char p0[0x10]; int w, h; };
struct Key { char p0[0xC]; Img **imgs; char p10[0x1F - 0x10]; unsigned char count; char p20[0xD4 - 0x20]; signed char flags; };
struct Cfg { Key *key; Key *tex; int mode; int kind; int space; unsigned char follow; int noScale; int ofsScale; int useScale; };
struct Sys { char p0[0x10]; M4 view; M4 world; short flags; char p92[0xF8 - 0x92]; Bones *bones; char pFC[0x120 - 0xFC]; V3 scale; };
struct Node { M4 mat; unsigned char c[4]; };
struct Obj { M4 mat; char p40[0x50]; V3 org, pos; char pA8[0xC8 - 0xA8]; short tex; char pCA[0x100 - 0xCA]; V3 scale; char p10C[0x190 - 0x10C]; char sub[8]; V3 ofs; Model *model; int f1A8; char p1AC[0x23D - 0x1AC]; signed char flags; short id, f240, link; };
extern "C" {
extern Cfg D_08AF08BC;
int func_08944860(void *);
Sys *func_08944184(void);
V3 *func_08998788(V3 *, float, float, float);
V4 *func_089989F8(V4 *, float, float, float, float);
void func_08998824(V3 *, const V3 *, const V3 *);
void Vfpu_Mat4Identity(M4 *);
void Vfpu_Mat4Mul(M4 *, const M4 *, const M4 *);
void Vfpu_Vec3Add(V3 *, const V3 *, const V3 *);
void Vfpu_Vec3Sub(V3 *, const V3 *, const V3 *);
Obj *func_0894D820(int);
Node *func_0894D8B0(int);
Node *func_0894D86C(int);
void func_08998B90(M4 *, const M4 *);
void func_08999198(M4 *, const M4 *);
void func_08940968(V3 *);
void func_08940B9C(M4 *);
void func_08946EA0(V3 *, const V3 *, const M4 *);
void func_08946F6C(V3 *, const V3 *, const M4 *);
void func_0893F9D4(Bones *, V4 *);
void func_0893F978(Bones *, M4 *);
void func_089440D4(V4 *, Bones *, int);
void func_08944084(M4 *, Bones *, int);
signed char func_08956E54(Img *);
void func_08956E24(Img *, int *, int *);
void func_08998CAC(M4 *, const M4 *, const void *);
void func_08998BD4(void *, const M4 *, const void *);
M4 *func_08944148(void);
M4 *func_08944154(void);
M4 *func_08944164(void);
M4 *func_08944174(void);
void func_089478A0(M4 *, const M4 *, float);
void func_089478D8(M4 *, const M4 *, float);
void func_08947910(M4 *, const M4 *, float);
int func_089568E4(void);
void func_08948668(Model *, unsigned char);
void func_089485A8(Model *, float);
void func_089485DC(Model *, int);
void func_089482FC(Model *, float, float, float);
void func_08948334(Model *, Node *);
float func_089441A0(void);
void func_08948578(Model *, int, float);
void func_08948310(Model *, V3 *);
void func_089483A8(Model *);
}
#define SCALE() func_089478A0(&m, &m, scl.x); func_089478D8(&m, &m, scl.y); func_08947910(&m, &m, scl.z)
#define MOVING() ((sys->flags & 1) || (sys->flags & 2) || (sys->flags & 4) || (sys->flags & 0x20))
#define APPLY(M) if (cam) func_08998BD4(out->m[3], M, out->m[3]); else Vfpu_Mat4Mul(out, M, out)
#define PLACE() { M4 u[3]; V4 uv[3]; } if (par) { par->m[3][0] = 0.0f; par->m[3][1] = 0.0f; par->m[3][2] = 0.0f; Vfpu_Mat4Mul(out, par, out); } \
    out->m[3][0] += pos.x; out->m[3][1] += pos.y; out->m[3][2] += pos.z; \
    if (D_08AF08BC.kind != 11 && MOVING() && !linked && !D_08AF08BC.noScale) { \
        if (rel) { APPLY(&sys->world); } \
        else { APPLY(&sys->view); } \
    }
static inline void TexSize(Key *k, signed char id, int *w, int *h)
{
    for (int i = 0; i < k->count; i++)
        if (func_08956E54(k->imgs[i]) == id) func_08956E24(k->imgs[i], w, h);
}
static inline M4 *CopyMat(M4 *d, const M4 *src)
{
    if (d) {
        *d = *src;
        return d;
    }
    return 0;
}
extern "C" float func_0894ADC0(Obj *o, M4 *out)
{
    float r = 0.0f;
    if (!(o->flags & 0x20)) {
        M4 m, n;
        V3 pos, scl, ofs;
        M4 a;
        int w, h;
        M4 *cam = 0;
        M4 *post = 0;
        M4 *par = 0;
        int space = D_08AF08BC.space;
        int hasOfs = func_08944860(o->sub);
        int ofsScale = (hasOfs != 0) & (D_08AF08BC.ofsScale != 0);
        int linked = 0;
        int rel = 0;
        func_08998788(&pos, 0.0f, 0.0f, 0.0f);
        func_08998788(&scl, 1.0f, 1.0f, 1.0f);
        func_08998788(&ofs, 1.0f, 1.0f, 1.0f);
        Sys *sys = func_08944184();
        V3 *scale = &o->scale;
        V3 *oofs = &o->ofs;
        Vfpu_Mat4Identity(&m);
        Vfpu_Mat4Identity(&n);
        Vfpu_Mat4Identity(out);
        pos = o->pos;
        if (D_08AF08BC.follow) {
            rel = 1;
            if (!D_08AF08BC.noScale) func_08998824(&pos, &pos, &sys->scale);
            switch (D_08AF08BC.kind) {
            case 6: {
                Obj *q = func_0894D820(o->link);
                if (q) {
                    int id = q->id;
                    if (id >= 0) {
                        Node *p = func_0894D8B0(id);
                        V3 t;
                        float x = p->mat.m[3][0], y = p->mat.m[3][1], z = p->mat.m[3][2];
                        func_08998788(&t, x, y, z);
                        Vfpu_Vec3Add(&pos, &pos, &t);
                        if (D_08AF08BC.follow == 2 && space != 7) {
                            func_08998B90(&a, &p->mat);
                            func_08999198(&a, &a);
                            par = &a;
                        }
                        linked = 1;
                    }
                }
                break;
            }
            case 17:
            case 18:
                if (D_08AF08BC.follow == 1) { V3 t; func_08940968(&t); Vfpu_Vec3Add(&pos, &t, &pos); }
                else if (D_08AF08BC.follow == 2) { M4 t; func_08940B9C(&t); func_08946EA0(&pos, &pos, &t); func_08998B90(&a, &t); par = &a; }
                break;
            case 21:
                if (sys->bones) {
                    if (D_08AF08BC.follow == 1) { V4 t; func_0893F9D4(sys->bones, &t); Vfpu_Vec3Add(&pos, (V3 *)&t, &pos); }
                    else if (D_08AF08BC.follow == 2) { M4 t; func_0893F978(sys->bones, &t); func_08946EA0(&pos, &pos, &t); func_08998B90(&a, &t); par = &a; }
                }
                break;
            case 22:
                if (sys->bones) {
                    if (D_08AF08BC.follow == 1) { V4 t; func_0893F9D4(sys->bones, &t); pos.x += t.x; pos.z += t.z; }
                    else if (D_08AF08BC.follow == 2) { M4 t; func_0893F978(sys->bones, &t); func_08998B90(&a, &t); par = &a; a.m[3][1] = 0.0f; func_08946EA0(&pos, &pos, &a); }
                }
                break;
            default:
                if ((unsigned)D_08AF08BC.kind >= 26 && (unsigned)D_08AF08BC.kind < 1026) {
                    if (sys->bones) {
                        if (D_08AF08BC.follow == 1) { V4 t; func_089440D4(&t, sys->bones, D_08AF08BC.kind - 26); Vfpu_Vec3Add(&pos, (V3 *)&t, &pos); }
                        else if (D_08AF08BC.follow == 2) { M4 t; func_08944084(&t, sys->bones, D_08AF08BC.kind - 26); func_08946EA0(&pos, &pos, &t); func_08998B90(&a, &t); par = &a; }
                    }
                }
                break;
            }
        } else if (D_08AF08BC.kind) {
            V3 t;
            V3 *org = &o->org;
            rel = 1;
            Vfpu_Vec3Sub(&t, &pos, org);
            if (!D_08AF08BC.noScale) func_08998824(&t, &t, &sys->scale);
            Vfpu_Vec3Add(&pos, org, &t);
        }
        switch (D_08AF08BC.mode) {
        case 0: {
            int id = o->tex;
            if (id >= 0) TexSize(D_08AF08BC.tex, id, &w, &h);
            else { w = 1; h = 1; }
            if (!D_08AF08BC.useScale) { scl.x = scale->x; scl.y = scale->y; scl.z = scale->z; }
            else { scl.x = scale->x; scl.y = scale->y; scl.z = scale->z; space = 4; }
            break;
        }
        case 2:
            scl.x = 1.0f; scl.y = 1.0f; scl.z = 1.0f;
            if (D_08AF08BC.useScale) space = 4;
            break;
        case 1:
            if (MOVING() && !linked && !D_08AF08BC.noScale) {
                if (rel) func_08946EA0(&pos, &pos, &sys->world);
                else func_08946EA0(&pos, &pos, &sys->view);
            }
            func_08998CAC(out, out, &pos);
            return r;
        case 4:
        case 6:
            scl = *scale;
            { int v = 4; if (!D_08AF08BC.useScale) v = 0; space = v; }
            break;
        case 5:
            scl.x = 1.0f; scl.y = 1.0f; scl.z = 1.0f;
            ofsScale = 0;
            break;
        case 7:
            scl.x = 1.0f; scl.y = 1.0f;
            break;
        }
        switch (space) {
        case 0:
        case 1:
            cam = func_08944148();
            break;
        case 2:
        case 3:
            cam = func_08944154();
            break;
        case 4:
            if (rel && !D_08AF08BC.noScale) func_08998824(&scl, &scl, &sys->scale);
            break;
        case 5:
            post = func_08944164();
            if (rel && !D_08AF08BC.noScale) func_08998824(&scl, &scl, &sys->scale);
            break;
        case 6:
            post = func_08944174();
            if (rel && !D_08AF08BC.noScale) func_08998824(&scl, &scl, &sys->scale);
            break;
        case 7:
            break;
        }
        if (cam) {
            if ((sys->flags & 4) && !D_08AF08BC.noScale) func_08998824(&scl, &scl, &sys->scale);
            if (space == 0 || space == 2) {
                if ((sys->flags & 4) && !rel && !D_08AF08BC.noScale) func_08998824(&pos, &pos, &sys->scale);
                if (hasOfs) {
                    if (ofsScale) {
                        V3 t;
                        t.x = scale->x; t.y = scale->y; t.z = scale->z;
                        func_08998824(&ofs, oofs, &t);
                        func_08946F6C(&ofs, &ofs, &o->mat);
                    } else {
                        func_08946F6C(&ofs, oofs, &o->mat);
                    }
                    Vfpu_Vec3Add(&pos, &pos, &ofs);
                    SCALE();
                    Vfpu_Mat4Mul(out, cam, &m);
                } else {
                    SCALE();
                    Vfpu_Mat4Mul(&n, &o->mat, &m);
                    Vfpu_Mat4Mul(out, cam, &n);
                }
                PLACE();
            } else {
                if (hasOfs) {
                    if (ofsScale) {
                        V3 t;
                        t.x = scale->x; t.y = scale->y; t.z = scale->z;
                        func_08998824(&ofs, oofs, &t);
                        func_08946F6C(&ofs, &ofs, &o->mat);
                    } else {
                        func_08946F6C(&ofs, oofs, &o->mat);
                    }
                }
                SCALE();
                Vfpu_Mat4Mul(&n, &o->mat, &m);
                if (hasOfs) { n.m[3][0] = ofs.x; n.m[3][1] = ofs.y; n.m[3][2] = ofs.z; }
                Vfpu_Mat4Mul(out, cam, &n);
                PLACE();
            }
        } else {
            if (hasOfs) {
                if (ofsScale) {
                    V3 v;
                    V4 q;
                    V3 t;
                    t.x = scale->x; t.y = scale->y; t.z = scale->z;
                    func_08998824(&v, oofs, &t);
                    float x = v.x, y = v.y, z = v.z; func_089989F8(&q, x, y, z, 1.0f);
                    func_08998CAC(&m, &m, &q);
                    Vfpu_Mat4Mul(&n, &o->mat, &m);
                    Vfpu_Mat4Identity(&m);
                    SCALE();
                    Vfpu_Mat4Mul(out, &n, &m);
                } else {
                    V4 q;
                    func_089989F8(&q, oofs->x, oofs->y, oofs->z, 1.0f);
                    SCALE();
                    func_08998CAC(&n, &m, &q);
                    Vfpu_Mat4Mul(out, &o->mat, &n);
                }
                if (post) Vfpu_Mat4Mul(out, out, post);
            } else {
                SCALE();
                if (post) {
                    Vfpu_Mat4Mul(&n, &o->mat, post);
                    Vfpu_Mat4Mul(out, &n, &m);
                } else if (o->model && D_08AF08BC.mode == 2) {
                    func_08998B90(out, &o->mat);
                } else {
                    Vfpu_Mat4Mul(out, &o->mat, &m);
                }
            }
            PLACE();
        }
        if (D_08AF08BC.key->flags & 0x10) out->m[3][2] = 0.0f;
        if (scl.x > scl.y) r = scl.x; else r = scl.y; r *= 1.5f;
    }
    if ((o->flags & 0x20) && out) CopyMat(out, &o->mat);
    if (o->model && D_08AF08BC.mode == 2) {
        if ((func_08944184()->flags & 0x2000) || func_089568E4()) func_08948668(o->model, 1);
        else func_08948668(o->model, 0);
        M4 work[14]; V3 last;
        Node *p = func_0894D86C(o->id);
        func_089485A8(o->model, p->c[3] / 255.0f);
        unsigned int cc;
        Model *md = o->model;
        cc = p->c[1] << 8 | p->c[0]; cc |= p->c[3] << 24; cc |= p->c[2] << 16;
        func_089485DC(md, cc);
        func_089482FC(o->model, p->mat.m[3][0], p->mat.m[3][1], p->mat.m[3][2]);
        func_08948334(o->model, p);
        func_08948578(o->model, o->f1A8, func_089441A0());
        func_08948310(o->model, &o->scale);
        func_089483A8(o->model);
    }
    return r;
}
