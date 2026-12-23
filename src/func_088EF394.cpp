struct V3 { float x, y, z; };
struct V2 { float x, y; };
struct __attribute__((aligned(16))) P { float x, y; int z, w; };
struct Vtx { short u, v; float x, y, z; };
struct Map { int w, h; short count, size; int fC; short *tiles; };
struct Tex { unsigned short fmt, order; int f4, f8, fC; char *data; int f14; Map *map; };
struct Res { int f0, f4; Tex *tex; };
struct Spr { int f0, w, h, fC, f10; Res *res; };
struct Layer { char pad0[8]; float ox, oy; int flags; int id, pal; char pad1C[8]; unsigned int color; V3 a; char pad34[0xC]; V3 b; char pad4C[0xC]; V3 c; };
extern "C" {
    Spr *func_088E766C(int);
    void func_088EE444(Spr *, int, int);
    void *sceGuGetMemory(int);
    float Vfpu_Sqrtf(float);
    void func_08998750(P *, const P *);
    void func_08997350(void);
    void func_08997110(int, int, int, int);
    void func_08996FA8(unsigned int);
    void func_0899728C(int, int, int, int, const void *);
    void sceGuDrawArray(int, int, int, const void *, const void *);
    int func_088EF394(Layer *s);
}
struct R2 { P a, b; };
inline void Nrm(P &o, const P &v) { R2 r; func_08998750(&r.a, &v); o = r.a; }
#define NRM(t) P t; Nrm(t, v); v = t;
int func_088EF394(Layer *s) {
    V2 d; P v; float sx; float sy; float fx; float fy; float mw; float mh; float ax; float ay; float ux; float uy; float vx; float dy; float y; int j; int n;
    Spr *spr = func_088E766C(s->id);
    if (!spr) return 0;
    Map *map = spr->res->tex->map;
    char *data = spr->res->tex->data;
    Vtx *verts = (Vtx *)sceGuGetMemory(map->count * 64);
    int bytes; int sz = map->size;
    switch (spr->res->tex->fmt) {
        case 4: bytes = (sz >> 1) * sz; break;
        case 5: bytes = sz * sz; break;
        default: bytes = sz * sz * 4; break;
    }
    func_088EE444(spr, s->pal, s->id);
    d.x = s->b.x - s->a.x; d.y = s->b.y - s->a.y;
    sx = Vfpu_Sqrtf(d.x * d.x + d.y * d.y) / (float)spr->w;
    d.x = s->c.x - s->a.x; d.y = s->c.y - s->a.y;
    sy = Vfpu_Sqrtf(d.x * d.x + d.y * d.y) / (float)spr->h;
    fx = 1.0f - (float)(map->size * map->w - spr->w) / (float)map->size;
    fy = 1.0f - (float)(map->size * map->h - spr->h) / (float)map->size;
    mw = map->w; mh = map->h;
    v.x = s->b.x - s->a.x; v.y = s->b.y - s->a.y;
    NRM(t)
    ax = v.x * sx * map->size * mw; ay = v.y * sx * map->size * mw;
    v.x = s->c.x - s->a.x; v.y = s->c.y - s->a.y;
    NRM(t2)
    uy = ay / map->w;
    vx = v.x * sy * map->size * mh / map->h;
    dy = v.y * sy * map->size * mh / map->h;
    ux = ax / map->w;
    n = 0;
    func_08997350();
    func_08997110(spr->res->tex->fmt, 0, 0, spr->res->tex->order);
    func_08996FA8(s->color);
    int flags = s->flags;
    if ((flags & 3) == 3) {
        y = s->a.y - (uy - fx * uy) - (dy - dy * fy) + s->oy; int last = -1;
        for (j = 0; j < map->h; j++) {
            int base = map->w * (map->h - j - 1);
            float py = y;
            float px = s->a.x + vx * j - (ux - fx * ux) - (vx - fy * vx) + s->ox;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + (map->w - i) - 1];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    verts[n].z = 0.0f; verts[i1].z = 0.0f; verts[i2].z = 0.0f; verts[i3].z = 0.0f;
                    verts[i1].v = verts[n].v = verts[i2].u = verts[n].u = map->size; verts[i3].v = verts[i2].v = verts[i3].u = verts[i1].u = 0;
                    verts[n].x = px; verts[n].y = py;
                    verts[i1].x = nx; verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx; verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx; verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) { func_0899728C(0, map->size, map->size, map->size, data + off); last = off; }
                    sceGuDrawArray(4, 0x800182, 4, 0, &verts[n]);
                    n += 4;
                }
                px = nx; py += uy;
            }
            y += dy;
        }
    } else if (flags & 1) {
        int last = -1; y = s->a.y - (uy - fx * uy) + s->oy; float xo = 0.0f; float ex = ux - fx * ux; float xz = s->a.x + s->ox; int base = 0;
        for (j = 0; j < map->h; j++) {
            float py = y;
            float px = xo + xz - ex;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + (map->w - i) - 1];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    verts[n].z = 0.0f; verts[i1].z = 0.0f; verts[i2].z = 0.0f; verts[i3].z = 0.0f;
                    verts[i3].v = verts[i2].v = verts[i2].u = verts[n].u = map->size; verts[n].v = verts[i1].v = verts[i3].u = verts[i1].u = 0;
                    verts[n].x = px; verts[n].y = py;
                    verts[i1].x = nx; verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx; verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx; verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) { func_0899728C(0, map->size, map->size, map->size, data + off); last = off; }
                    sceGuDrawArray(4, 0x800182, 4, 0, &verts[n]);
                    n += 4;
                }
                px = nx; py += uy;
            }
            y += dy; xo += vx; base += map->w;
        }
    } else if (flags & 2) {
        y = s->a.y - (dy - dy * fy) + s->oy; int last = -1;
        for (j = 0; j < map->h; j++) {
            int base = map->w * (map->h - j - 1);
            float py = y;
            float px = s->a.x + vx * j - (vx - fy * vx) + s->ox;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + i];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    verts[n].z = 0.0f; verts[i1].z = 0.0f; verts[i2].z = 0.0f; verts[i3].z = 0.0f;
                    verts[i3].v = verts[i2].v = verts[i2].u = verts[n].u = 0; verts[i3].u = verts[i1].u = verts[i1].v = verts[n].v = map->size;
                    verts[n].x = px; verts[n].y = py;
                    verts[i1].x = nx; verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx; verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx; verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) { func_0899728C(0, map->size, map->size, map->size, data + off); last = off; }
                    sceGuDrawArray(4, 0x800182, 4, 0, &verts[n]);
                    n += 4;
                }
                px = nx; py += uy;
            }
            y += dy;
        }
    } else {
        y = s->a.y + s->oy; float xz = s->a.x + s->ox; int base = 0; int last = -1; float xo = 0.0f;
        for (j = 0; j < map->h; j++) {
            float py = y;
            float px = xo + xz;
            int i = base; int end = i + map->w; for (; i < end; i++) {
                int tile = map->tiles[i];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    verts[n].z = 0.0f; verts[i1].z = 0.0f; verts[i2].z = 0.0f; verts[i3].z = 0.0f;
                    verts[n].v = verts[i1].v = verts[i2].u = verts[n].u = 0; verts[i1].u = verts[i3].u = verts[i2].v = verts[i3].v = map->size;
                    verts[n].x = px; verts[n].y = py;
                    verts[i1].x = nx; verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx; verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx; verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) { func_0899728C(0, map->size, map->size, map->size, data + off); last = off; }
                    sceGuDrawArray(4, 0x800182, 4, 0, &verts[n]);
                    n += 4;
                }
                px = nx; py += uy;
            }
            y += dy; xo += vx; base += map->w;
        }
    }
    return 1;
}
