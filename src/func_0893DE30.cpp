struct __attribute__((aligned(16))) V2 { float x, y; int z, w; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct __attribute__((aligned(16))) M4 { float m[4][4]; };
struct Vtx { float u, v; int color; float x, y, z; };
struct Frame { int id; float x, y; };
struct Ext { int f0, f4, f8; float sx, sy; int f14[6]; int tint; unsigned int flags; };
struct Entry { unsigned int flags; int tex; int a, b; int pri; int parent; int f18; int *anim; int f20; int f24; int frame; int f2C[3]; float vx; int p3C[7]; float vy; int p5C[7]; float vz; char p7C[0x1A0 - 0x7C]; M4 mtx; };
struct Obj { char p0[0x50]; Ext *ext; char p54[0x34]; Entry *list; char p8C[0x44]; int layer; };
struct Cam { float scale; float f4[3]; float x, y; };
struct ImgC { char p[0x14]; unsigned int flags; };
struct ImgB { char p[8]; ImgC *c; };
struct Img { int f0; int w, h; int cx, cy; ImgB *b; };
extern "C" {
extern Cam *D_08A297A0;
extern M4 D_08B69B80;
int func_0893DE30(Obj *, Entry *, int, int, float, float);
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Mat4Mul(M4 *, const M4 *, const M4 *);
void Vfpu_Mat4Identity(M4 *);
void func_08998CAC(M4 *, M4 *, V4 *);
void func_08998BD4(V4 *, M4 *, V4 *);
Img *TexBank_GetImage(int);
int Gfx_DrawPoly(float, float, Vtx *, int, int, int, int, int);
int func_088E859C(float, float, Vtx *, int, int, int, int, int);
}
inline V2 ToCam(float x, float y) { V2 r; r.x = x - D_08A297A0->x; r.y = y - D_08A297A0->y; return r; }
#define TOVIEW(E, M) \
    if (E->flags & 0x20) { \
        V2 d; \
        d = ToCam(M.m[3][0], M.m[3][1]); \
        M.m[3][0] = d.x; \
        M.m[3][1] = d.y; \
        if (D_08A297A0->scale != 1.0f) Vfpu_Mat4Mul(&M, &D_08B69B80, &M); \
        E->vx = M.m[3][0]; \
        E->vy = M.m[3][1]; \
        E->vz = M.m[3][2]; \
    }
#define SPOS(k, i) v[k].x = out[i].x; v[k].y = out[i].y;
#define SUV(k, i) v[k].u = uv[i].x; v[k].v = uv[i].y;
#define PT(i, X, Y, U, V) pos[i].x = X; pos[i].y = Y; pos[i].z = 0.0f; uv[i].x = U; uv[i].y = V;
int func_0893DE30(Obj *o, Entry *e, int color, int no, float x, float y)
{
    M4 m, w, pm, r, q;
    if (e->parent == -1) return 1;
    int *anim = e->anim;
    int k = e->frame * 3; k += 2;
    Frame *fr = (Frame *)&anim[k];
    int id = anim[k];
    memcpy(&m, &e->mtx, sizeof(M4));
    TOVIEW(e, m)
    Entry *par = &o->list[e->parent];
    if (par) {
        memcpy(&pm, &par->mtx, sizeof(M4));
        TOVIEW(par, pm)
    } else {
        memcpy(&pm, &e->mtx, sizeof(M4));
    }
    if (id != -1) {
        id = e->tex >> 16 << 16 | (id & 0xFFFF);
        Img *img = TexBank_GetImage(id);
        if (img) {
            V4 uv[11];
            V4 pos[11];
            V4 out[11];
            V4 p, t;
            Vtx v[4];
            int i;
            Vfpu_Mat4Identity(&r);
            t.x = 0.0f;
            t.y = fr->y + (float)par->f24;
            t.z = 0.0f;
            t.w = 1.0f;
            func_08998CAC(&r, &r, &t);
            Vfpu_Mat4Mul(&pm, &pm, &r);
            memcpy(&q, &par->mtx, sizeof(M4));
            if (D_08A297A0->scale != 1.0f) Vfpu_Mat4Mul(&q, &D_08B69B80, &q);
            q.m[3][0] = 0.0f;
            q.m[3][1] = 0.0f;
            p.x = fr->x;
            p.y = 0.0f;
            p.z = 0.0f;
            p.w = 1.0f;
            func_08998BD4(&t, &q, &p);
            p.x = t.x;
            p.y = t.y;
            Vfpu_Mat4Identity(&w);
            t.x = 0.0f;
            t.y = fr->y;
            t.z = 0.0f;
            t.w = 1.0f;
            func_08998CAC(&w, &w, &t);
            Vfpu_Mat4Mul(&m, &m, &w);
            float th = (float)img->h; float tw = (float)img->w; float cx = (float)img->cx; float cy = (float)img->cy;
            float off = th * fr->y / th;
            PT(0, -cx, -cy, 0.0f, 0.0f)
            PT(1, 0.0f, -cy, tw * 0.5f, 0.0f)
            PT(2, cx, -cy, tw, 0.0f)
            PT(3, -cx, -fr->y, 0.0f, th * 0.5f - off)
            PT(4, 0.0f, -fr->y, tw * 0.5f, th * 0.5f - off)
            PT(5, cx, -fr->y - 15.0f, tw, th * 0.5f + th * 0.5f * pos[5].y / cy)
            PT(6, -cx, -fr->y, 0.0f, uv[3].y)
            PT(7, cx, 15.0f - fr->y, tw, th * 0.5f + th * 0.5f * pos[7].y / cy)
            PT(8, -cx, cy, 0.0f, th)
            PT(9, 0.0f, cy, tw * 0.5f, th)
            PT(10, cx, cy, tw, th)
            if (pos[5].y < pos[0].y) pos[5].y = pos[0].y;
            if (pos[7].y > pos[10].y) pos[7].y = pos[10].y;
            for (i = 0; i < 11; i++) pos[i].w = 1.0f;
            if (e) {
                for (i = 0; i < 6; i++) {
                    func_08998BD4(&t, &m, &pos[i]);
                    out[i].x = t.x + p.x;
                    out[i].y = t.y + p.y;
                }
                for (i = 6; i < 11; i++) {
                    func_08998BD4(&t, &pm, &pos[i]);
                    out[i].x = t.x + p.x;
                    out[i].y = t.y + p.y;
                }
            } else {
                for (i = 0; i < 11; i++) {
                    func_08998BD4(&t, &m, &pos[i]);
                    out[i].x = pos[i].x;
                    out[i].y = pos[i].y;
                }
            }
            for (i = 0; i < 4; i++) {
                v[i].z = 0.0f;
                v[i].color = color;
            }
            SPOS(0, 4) SPOS(1, 5) SPOS(2, 7) SUV(0, 4) SUV(1, 5) SUV(2, 7)
            func_088E859C(x, y, v, e->a, e->b, id, o->layer, e->pri);
            SPOS(0, 3) SPOS(1, 4) SPOS(2, 6) SUV(0, 3) SUV(1, 4) SUV(2, 6)
            func_088E859C(x, y, v, e->a, e->b, id, o->layer, e->pri);
            SPOS(0, 0) SPOS(1, 1) SPOS(2, 3) SPOS(3, 4) SUV(0, 0) SUV(1, 1) SUV(2, 3) SUV(3, 4)
            Gfx_DrawPoly(x, y, v, e->a, e->b, id, o->layer, e->pri);
            SPOS(0, 1) SPOS(1, 2) SPOS(2, 4) SPOS(3, 5) SUV(0, 1) SUV(1, 2) SUV(2, 4) SUV(3, 5)
            Gfx_DrawPoly(x, y, v, e->a, e->b, id, o->layer, e->pri);
            SPOS(0, 6) SPOS(1, 4) SPOS(2, 8) SPOS(3, 9) SUV(0, 6) SUV(1, 4) SUV(2, 8) SUV(3, 9)
            Gfx_DrawPoly(x, y, v, e->a, e->b, id, o->layer, e->pri);
            SPOS(0, 4) SPOS(1, 7) SPOS(2, 9) SPOS(3, 10) SUV(0, 4) SUV(1, 7) SUV(2, 9) SUV(3, 10)
            Gfx_DrawPoly(x, y, v, e->a, e->b, id, o->layer, e->pri);
        }
    }
    return 1;
}
