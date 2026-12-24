#include "game/vec.h"
#include "game/tex_ref.h"

struct Vtx {
    short u, v;
    float x, y, z;
};

struct Map {
    int w, h;
    short count, size;
    int fC;
    short *tiles;
};

struct Tex {
    unsigned short fmt, order;
    int f4, f8, fC;
    char *data;
    int f14;
    Map *map;
};

struct Res {
    int f0, f4;
    Tex *tex;
};

struct Layer {
    char pad0[8];
    float ox, oy;
    int flags;
    int id, pal;
    char pad1C[8];
    unsigned int color;
    Vec3 a;
    char pad34[0xC];
    Vec3 b;
    char pad4C[0xC];
    Vec3 c;
};

extern "C" {
TexRef *Gfx_UseTexture(int);
void Gfx_BindTexture(TexRef *, int, int);
void *sceGuGetMemory(int);
float Vfpu_Sqrtf(float);
void Vfpu_Vec2Normalize(Vec2WA *, const Vec2WA *);
void sceGuTexFlush(void);
void sceGuTexMode(int, int, int, int);
void sceGuColor(unsigned int);
void sceGuTexImage(int, int, int, int, const void *);
void sceGuDrawArray(int, int, int, const void *, const void *);
int GfxCmd_RunTiledImage(Layer *s);
}

struct R2 {
    Vec2WA a, b;
};

inline void Nrm(Vec2WA &o, const Vec2WA &v)
{
    R2 r;
    Vfpu_Vec2Normalize(&r.a, &v);
    o = r.a;
}

#define NRM(t)                                                                                                         \
    Vec2WA t;                                                                                                          \
    Nrm(t, v);                                                                                                         \
    v = t;

int GfxCmd_RunTiledImage(Layer *s)
{
    Vec2 d;
    Vec2WA v;
    float sx;
    float sy;
    float fx;
    float fy;
    float mw;
    float mh;
    float ax;
    float ay;
    float ux;
    float uy;
    float vx;
    float dy;
    float y;
    int j;
    int n;
    TexRef *spr = Gfx_UseTexture(s->id);
    if (!spr)
        return 0;
    Map *map = ((Res *)spr->texture)->tex->map;
    char *data = ((Res *)spr->texture)->tex->data;
    Vtx *verts = (Vtx *)sceGuGetMemory(map->count * 64);
    int bytes;
    int sz = map->size;
    switch (((Res *)spr->texture)->tex->fmt) {
    case 4:
        bytes = (sz >> 1) * sz;
        break;
    case 5:
        bytes = sz * sz;
        break;
    default:
        bytes = sz * sz * 4;
        break;
    }
    Gfx_BindTexture(spr, s->pal, s->id);
    d.x = s->b.x - s->a.x;
    d.y = s->b.y - s->a.y;
    sx = Vfpu_Sqrtf(d.x * d.x + d.y * d.y) / (float)spr->width;
    d.x = s->c.x - s->a.x;
    d.y = s->c.y - s->a.y;
    sy = Vfpu_Sqrtf(d.x * d.x + d.y * d.y) / (float)spr->height;
    fx = 1.0f - (float)(map->size * map->w - spr->width) / (float)map->size;
    fy = 1.0f - (float)(map->size * map->h - spr->height) / (float)map->size;
    mw = map->w;
    mh = map->h;
    v.x = s->b.x - s->a.x;
    v.y = s->b.y - s->a.y;
    NRM(t)
    ax = v.x * sx * map->size * mw;
    ay = v.y * sx * map->size * mw;
    v.x = s->c.x - s->a.x;
    v.y = s->c.y - s->a.y;
    NRM(t2)
    uy = ay / map->w;
    vx = v.x * sy * map->size * mh / map->h;
    dy = v.y * sy * map->size * mh / map->h;
    ux = ax / map->w;
    n = 0;
    sceGuTexFlush();
    sceGuTexMode(((Res *)spr->texture)->tex->fmt, 0, 0, ((Res *)spr->texture)->tex->order);
    sceGuColor(s->color);
    int flags = s->flags;
    if ((flags & 3) == 3) {
        y = s->a.y - (uy - fx * uy) - (dy - dy * fy) + s->oy;
        int last = -1;
        for (j = 0; j < map->h; j++) {
            int base = map->w * (map->h - j - 1);
            float py = y;
            float px = s->a.x + vx * j - (ux - fx * ux) - (vx - fy * vx) + s->ox;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + (map->w - i) - 1];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    verts[n].z = 0.0f;
                    verts[i1].z = 0.0f;
                    verts[i2].z = 0.0f;
                    verts[i3].z = 0.0f;
                    verts[i1].v = verts[n].v = verts[i2].u = verts[n].u = map->size;
                    verts[i3].v = verts[i2].v = verts[i3].u = verts[i1].u = 0;
                    verts[n].x = px;
                    verts[n].y = py;
                    verts[i1].x = nx;
                    verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx;
                    verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx;
                    verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + off);
                        last = off;
                    }
                    sceGuDrawArray(4, 0x800182, 4, 0, &verts[n]);
                    n += 4;
                }
                px = nx;
                py += uy;
            }
            y += dy;
        }
    } else if (flags & 1) {
        int last = -1;
        y = s->a.y - (uy - fx * uy) + s->oy;
        float xo = 0.0f;
        float ex = ux - fx * ux;
        float xz = s->a.x + s->ox;
        int base = 0;
        for (j = 0; j < map->h; j++) {
            float py = y;
            float px = xo + xz - ex;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + (map->w - i) - 1];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    verts[n].z = 0.0f;
                    verts[i1].z = 0.0f;
                    verts[i2].z = 0.0f;
                    verts[i3].z = 0.0f;
                    verts[i3].v = verts[i2].v = verts[i2].u = verts[n].u = map->size;
                    verts[n].v = verts[i1].v = verts[i3].u = verts[i1].u = 0;
                    verts[n].x = px;
                    verts[n].y = py;
                    verts[i1].x = nx;
                    verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx;
                    verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx;
                    verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + off);
                        last = off;
                    }
                    sceGuDrawArray(4, 0x800182, 4, 0, &verts[n]);
                    n += 4;
                }
                px = nx;
                py += uy;
            }
            y += dy;
            xo += vx;
            base += map->w;
        }
    } else if (flags & 2) {
        y = s->a.y - (dy - dy * fy) + s->oy;
        int last = -1;
        for (j = 0; j < map->h; j++) {
            int base = map->w * (map->h - j - 1);
            float py = y;
            float px = s->a.x + vx * j - (vx - fy * vx) + s->ox;
            for (int i = 0; i < map->w; i++) {
                int tile = map->tiles[base + i];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    verts[n].z = 0.0f;
                    verts[i1].z = 0.0f;
                    verts[i2].z = 0.0f;
                    verts[i3].z = 0.0f;
                    verts[i3].v = verts[i2].v = verts[i2].u = verts[n].u = 0;
                    verts[i3].u = verts[i1].u = verts[i1].v = verts[n].v = map->size;
                    verts[n].x = px;
                    verts[n].y = py;
                    verts[i1].x = nx;
                    verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx;
                    verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx;
                    verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + off);
                        last = off;
                    }
                    sceGuDrawArray(4, 0x800182, 4, 0, &verts[n]);
                    n += 4;
                }
                px = nx;
                py += uy;
            }
            y += dy;
        }
    } else {
        y = s->a.y + s->oy;
        float xz = s->a.x + s->ox;
        int base = 0;
        int last = -1;
        float xo = 0.0f;
        for (j = 0; j < map->h; j++) {
            float py = y;
            float px = xo + xz;
            int i = base;
            int end = i + map->w;
            for (; i < end; i++) {
                int tile = map->tiles[i];
                float nx = px + ux;
                if (tile != -1) {
                    int i1 = n + 1, i2 = n + 2, i3 = n + 3;
                    verts[n].z = 0.0f;
                    verts[i1].z = 0.0f;
                    verts[i2].z = 0.0f;
                    verts[i3].z = 0.0f;
                    verts[n].v = verts[i1].v = verts[i2].u = verts[n].u = 0;
                    verts[i1].u = verts[i3].u = verts[i2].v = verts[i3].v = map->size;
                    verts[n].x = px;
                    verts[n].y = py;
                    verts[i1].x = nx;
                    verts[i1].y = verts[n].y + uy;
                    verts[i2].x = px + vx;
                    verts[i2].y = verts[n].y + dy;
                    verts[i3].x = verts[i1].x + vx;
                    verts[i3].y = verts[i2].y + uy;
                    int off = bytes * tile;
                    if (last != off) {
                        sceGuTexImage(0, map->size, map->size, map->size, data + off);
                        last = off;
                    }
                    sceGuDrawArray(4, 0x800182, 4, 0, &verts[n]);
                    n += 4;
                }
                px = nx;
                py += uy;
            }
            y += dy;
            xo += vx;
            base += map->w;
        }
    }
    return 1;
}
