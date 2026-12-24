#include "game/gfx_vertex.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct Plane {
    float x, y, z, w;
    float scale;
    float pad[3];
} Plane;

typedef struct Dist {
    float f;
} Dist;

extern TexColorVertex D_08ADF1D0[32];
extern TexColorVertex D_08ADF4D0[2][32];
int Model_GetVertexFormat(int, int, int);
void *sceGuGetMemory(int);
void *memcpy(void *, const void *, unsigned int);
void sceGuDrawArray(int, int, int, const void *, const void *);
int ModelClip_ClipTriangle(int fmt, Plane *plane, int n, TexColorVertex *src);
#ifdef __cplusplus
}
#endif
#define Bits(f) (*(unsigned int *)&(f))
#define Sign(f) ((Bits(f) & 0x80000000) >> 31)
#define R(c) ((c) & 0xFF)
#define G(c) ((c) >> 8 & 0xFF)
#define B(c) ((c) >> 16 & 0xFF)
#define A(c) ((c) >> 24 & 0xFF)
#define Chan(X, a, b, t, s) ((int)((t) * (float)X(a) + (s) * (float)X(b)) & 0xFF)
#define Mix(a, b, t, s)                                                                                                \
    (Chan(R, a, b, t, s) | Chan(A, a, b, t, s) << 24 | Chan(B, a, b, t, s) << 16 | Chan(G, a, b, t, s) << 8)
#define VCopy(d, s)                                                                                                    \
    ((d)->u = (s)->u, (d)->v = (s)->v, (d)->x = (s)->x, (d)->y = (s)->y, (d)->z = (s)->z, (d)->color = (s)->color)

int ModelClip_ClipTriangle(int fmt, Plane *plane, int n, TexColorVertex *src)
{
    Dist dist[18];
    unsigned int count = 0;
    int buf = 0;
    unsigned int num = 3;
    int clipped = 0;
    int vtype = Model_GetVertexFormat(fmt, 0, 7);
    while (n-- > 0) {
        TexColorVertex *first = src;
        TexColorVertex *prev = 0;
        TexColorVertex *dst;
        if (n == 0)
            dst = D_08ADF1D0;
        else
            dst = D_08ADF4D0[buf];
        int mask = 0;
        unsigned int k;
        TexColorVertex *v = src;
        for (k = 0; k < num; k++) {
            dist[k].f =
                (src[k].x * 0.1f * plane->x + src[k].y * 0.1f * plane->y + src[k].z * 0.1f * plane->z + plane->w) *
                plane->scale;
            mask |= 1 << Sign(dist[k].f);
        }
        dist[k] = dist[0];
        switch (mask) {
        case 0:
            return -1;
        case 1:
            if (n == 0) {
                if (!clipped)
                    return 1;
                unsigned int m = num;
                while (m-- != 0) {
                    VCopy(dst, src);
                    dst++;
                    src++;
                }
                unsigned int size = num * sizeof(TexColorVertex);
                TexColorVertex *mem = (TexColorVertex *)sceGuGetMemory(size);
                memcpy(mem, D_08ADF1D0, size);
                sceGuDrawArray(5, vtype, num, 0, mem);
                return 0;
            }
            plane++;
            continue;
        case 2:
            return 0;
        case 3:
            break;
        }
        for (k = 0; k <= num; k++) {
            if (k != 0 && (Sign(dist[k - 1].f) ^ Sign(dist[k].f))) {
                float t = dist[k].f == dist[k - 1].f ? 0.0f : dist[k].f / (dist[k].f - dist[k - 1].f);
                float s = 1.0f - t;
                clipped = 1;
                dst->u = t * prev->u + s * src->u;
                dst->v = t * prev->v + s * src->v;
                dst->x = t * prev->x + s * src->x;
                dst->y = t * prev->y + s * src->y;
                dst->z = t * prev->z + s * src->z;
                int c;
                if (prev->color == 0xFFFFFFFF && src->color == 0xFFFFFFFF)
                    c = 0xFFFFFFFF;
                else
                    c = Mix(prev->color, src->color, t, s);
                dst->color = c;
                dst++;
                count++;
            }
            if (!(Bits(dist[k].f) & 0x80000000)) {
                VCopy(dst, src);
                dst++;
                count++;
            }
            prev = src;
            src++;
            if (k == num - 1)
                src = first;
        }
        if (count == 0)
            return 0;
        src = D_08ADF4D0[buf];
        num = count;
        count = 0;
        buf = (buf + 1) & 1;
        plane++;
    }
    if (clipped) {
        unsigned int size = num * sizeof(TexColorVertex);
        TexColorVertex *mem = (TexColorVertex *)sceGuGetMemory(size);
        memcpy(mem, D_08ADF1D0, size);
        sceGuDrawArray(5, vtype, num, 0, mem);
        return 0;
    }
    return 1;
}
