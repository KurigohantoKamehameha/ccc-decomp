struct __attribute__((aligned(16))) V2 { float x, y; int z, w; };
struct __attribute__((aligned(16))) V4 { float x, y, z, w; };
struct __attribute__((aligned(16))) M4 { float m[4][4]; };
struct Vtx { float u, v; int color; float x, y, z; };
struct Frame { int id; float x, y; };
struct Ext { int f0, f4, f8; float sx, sy; int f14[6]; int tint; int flags; };
struct Entry { unsigned int flags; int tex; int a, b; int pri; int parent; int f18; int *anim; int f20; int f24; int frame; int f2C[3]; float vx; int p3C[7]; float vy; int p5C[7]; float vz; char p7C[0x1A0 - 0x7C]; M4 mtx; };
struct Obj { char p0[0x50]; Ext *ext; char p54[0x34]; Entry *list; char p8C[0x44]; int layer; };
struct Cam { float scale; float f4[3]; float x, y; };
struct ImgC { char p[0x14]; int flags; };
struct ImgB { char p[8]; ImgC *c; };
struct Img { int f0; int w, h; int cx, cy; ImgB *b; };
extern "C" {
extern Cam *D_08A297A0;
extern M4 D_08B69B80;
int func_0893DE30(Obj *, Entry *, int, int, float, float);
int func_0893D368(Obj *, Entry *, int, int, float, float);
int func_0893E8F4(Obj *, Entry *, int, int, float, float);
void *memcpy(void *, const void *, unsigned int);
void Vfpu_Mat4Mul(M4 *, const M4 *, const M4 *);
void Vfpu_Mat4Identity(M4 *);
void func_08998CAC(M4 *, M4 *, V4 *);
void func_08998BD4(V4 *, M4 *, V4 *);
Img *TexBank_GetImage(int);
int func_088E8A48(void (*)(void), int, int);
int func_088E8AFC(int, int, int);
int func_088E890C(float, float, Vtx *, int, int, int, int, int);
int Gfx_DrawPoly(float, float, Vtx *, int, int, int, int, int);
void func_088E765C(void);
void func_088E764C(void);
void func_088EE434(void);
void func_088EE424(void);
}
inline V2 ToCam(float x, float y) {
    V2 r;
    r.x = x - D_08A297A0->x;
    r.y = y - D_08A297A0->y;
    return r;
}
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
inline void DrawQuad(Vtx *v, Img *img, int id, Obj *o, Entry *e, int a, float x, float y) { if (img->b->c->flags & 1) func_088E890C(x, y, v, a, e->b, id, o->layer, e->pri); else Gfx_DrawPoly(x, y, v, a, e->b, id, o->layer, e->pri); }
#define DRAW_COLORED(COLOR, TEX_A) \
    for (i = 0; i < 4; i++) v[i].color = COLOR; \
    DrawQuad(v, img, id, o, e, TEX_A, x, y);
#define CORNER(i, X, Y) c[i].x = X; c[i].y = Y; c[i].z = 0.0f; c[i].w = 1.0f;
#define VPOS(i, X, Y) v[i].x = X; v[i].y = Y; v[i].z = 0.0f;
#define VUV(i, U, V) v[i].u = U; v[i].v = V;
int func_0893E8F4(Obj *o, Entry *e, int color, int no, float x, float y)
{
    int alpha = color >> 24 & 0xFF;
    if (!alpha) return 1;
    if (e->flags & 8) return func_0893D368(o, e, color, no, x, y);
    if (e->flags & 0x10) return func_0893DE30(o, e, color, no, x, y);
    int i;
    M4 m;
    Ext *ext = o->ext;
    int id = e->frame * 3 + 2;
    M4 t;
    Frame *fr = (Frame *)(e->anim + id);
    id = (e->flags & 0x400) ? e->tex : e->anim[id];
    memcpy(&m, &e->mtx, sizeof(M4));
    TOVIEW(e, m)
    if (id != -1) {
        id = e->tex >> 16 << 16 | (id & 0xFFFF);
        Img *img = TexBank_GetImage(id);
        if (img) {
            float dx = 0.0f;
            float dy = dx;
            if (ext) {
                if (ext[no].flags & 0x400) dx = -((float)img->cx * ext[no].sx * (1.0f / (ext[no].sx + 1.0f)));
                else if (ext[no].flags & 0x800) dx = (float)img->cx * ext[no].sx * (1.0f / (ext[no].sx + 1.0f));
                if (ext[no].flags & 0x1000) dy = -((float)img->cy * ext[no].sy * (1.0f / (ext[no].sy + 1.0f)));
                else if (ext[no].flags & 0x2000) dy = (float)img->cy * ext[no].sy * (1.0f / (ext[no].sy + 1.0f));
            }
            V4 p;
            V4 c[4];
            Vtx v[4];
            p.x = fr->x + dx;
            p.y = fr->y + dy;
            p.z = 0.0f;
            p.w = 1.0f;
            Vfpu_Mat4Identity(&t);
            func_08998CAC(&t, &t, &p);
            Vfpu_Mat4Mul(&m, &m, &t);
            VUV(0, 0.0f, 0.0f)
            VUV(1, (float)img->w, 0.0f)
            VUV(2, 0.0f, (float)img->h)
            VUV(3, (float)img->w, (float)img->h)
            if (e) {
                CORNER(0, -(float)img->cx, -(float)img->cy)
                CORNER(1, (float)img->cx, -(float)img->cy)
                CORNER(2, -(float)img->cx, (float)img->cy)
                CORNER(3, (float)img->cx, (float)img->cy)
                for (i = 0; i < 4; i++) {
                    func_08998BD4(&p, &m, &c[i]);
                    VPOS(i, p.x, p.y)
                }
            } else {
                VPOS(0, -(float)img->cx, -(float)img->cy)
                VPOS(1, (float)img->cx, -(float)img->cy)
                VPOS(2, -(float)img->cx, (float)img->cy)
                VPOS(3, (float)img->cx, (float)img->cy)
            }
            if (ext) {
                if (e->flags & 0x1000) {
                    func_088E8A48(func_088E765C, o->layer, e->pri);
                    func_088E8AFC(0xFF000000, o->layer, e->pri);
                    color = alpha << 24 | 0xFFFFFF;
                } else if (ext[no].flags & 0x4000) {
                    func_088E8A48(func_088E764C, o->layer, e->pri);
                    func_088E8AFC(color, o->layer, e->pri);
                    color = alpha << 24 | 0xFFFFFF;
                } else if (ext[no].flags & 0x8000) {
                    func_088E8A48(func_088E765C, o->layer, e->pri);
                    func_088E8AFC(color, o->layer, e->pri);
                    color = alpha << 24 | 0xFFFFFF;
                }
            }
            DRAW_COLORED(color, e->a)
            if (ext) {
                if ((ext[no].flags & 0xC000) || (e->flags & 0x1000)) func_088E8A48(func_088EE434, o->layer, e->pri);
                if (ext[no].tint >> 24 & 0xFF) {
                    func_088E8A48(func_088EE424, o->layer, e->pri);
                    func_088E8AFC(ext[no].tint, o->layer, e->pri);
                    DRAW_COLORED(ext[no].tint, 0)
                    func_088E8A48(func_088EE434, o->layer, e->pri);
                }
            }
        }
    }
    return 1;
}
