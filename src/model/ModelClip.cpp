#include "game/addr.h"
#include "game/camera.h"
#include "game/camera_funcs.h"
#include "game/camera_globals.h"
#include "game/game_camera.h"
#include "game/gfx_vertex.h"
#include "game/libc_funcs.h"
#include "game/model_clip_funcs.h"
#include "game/model_funcs.h"
#include "game/psp_funcs.h"
#include "game/vec.h"
#include "game/gu.h"
#ifdef CCC_PORT
#include "label.h"
#endif

extern "C" {
extern float sqrtf(float);
extern TexColorVertex g_ClipVertices[32];
extern TexColorVertex g_ClipBuffers[2][32];
}

typedef struct Plane {
    Vec4 v;
    float scale;
    float pad[3];
} Plane;

extern "C" {
extern Plane g_ClipPlanes[5];
}

#ifdef CCC_PORT
// Tilts a side outwards. Both planes point into the view.
static void WidenPlane(Vec4 *side, const Vec4 *front)
{
    const float share = 0.2f;
    float x = side->x + front->x * share;
    float y = side->y + front->y * share;
    float z = side->z + front->z * share;
    float length = sqrtf(x * x + y * y + z * z);
    side->x = x / length;
    side->y = y / length;
    side->z = z / length;
    side->w = (side->w + front->w * share) / length;
}
#endif

int ModelClip_UpdatePlanes(void)
{
    Camera *camera = ((Camera *)&g_Camera->camera);
    Camera_UpdateFrustum(camera);
    {
        int idx[5] = {0, 2, 3, 4, 5};
        int i;
        for (i = 0; i < 5; i++) {
            g_ClipPlanes[i].v.x = camera->frustumPlanes[idx[i]].x;
            g_ClipPlanes[i].v.y = camera->frustumPlanes[idx[i]].y;
            g_ClipPlanes[i].v.z = camera->frustumPlanes[idx[i]].z;
            g_ClipPlanes[i].v.w = camera->frustumPlanes[idx[i]].w;
            g_ClipPlanes[i].scale = 0.0f;
        }
#ifdef CCC_PORT
        // A little more than the screen shows, for pictures between two steps
        for (i = 1; i < 5; i++)
            WidenPlane(&g_ClipPlanes[i].v, &g_ClipPlanes[0].v);
#endif
    }
    return 0;
}

float ModelClip_GetPlaneDistance(const Vec4 *p, const Vec4 *n)
{
    return (n->x * p->x + n->y * p->y + n->z * p->z + n->w) / sqrtf(n->x * n->x + n->y * n->y + n->z * n->z);
}

int ModelClip_DrawStrip(void *ctx, void *a, int b, int c, TexColorVertex *texColorVertex, unsigned int n)
{
    void *vt = (void *)Model_GetVertexFormat((Model *)ctx, 0, c);
    unsigned int i;
#ifdef CCC_PORT
    Label_CutShapes();
#endif
    for (i = 0; i + 2 < n; i++, texColorVertex++) {
        if (ModelClip_ClipTriangle((Addr)ctx, (Plane *)a, b, texColorVertex) != 0)
            sceGuDrawArray(GU_TRIANGLE_STRIP, vt, 3, 0, texColorVertex);
    }
#ifdef CCC_PORT
    Label_Shapes(0, 0);
#endif
    return 0;
}

typedef struct Tri {
    char b[0x48];
} Tri;

extern "C" {
int ModelClip_DrawTriangles(void *ctx, void *a, int b, int c, Tri *triangle, unsigned int n)
{
    void *vt = (void *)Model_GetVertexFormat((Model *)ctx, 0, c);
    unsigned int i;
#ifdef CCC_PORT
    Label_CutShapes();
#endif
    for (i = 0; i < n; i += 3, triangle++) {
        if (ModelClip_ClipTriangle((Addr)ctx, (Plane *)a, b, (TexColorVertex *)triangle) != 0)
            sceGuDrawArray(GU_TRIANGLE_STRIP, vt, 3, 0, triangle);
    }
#ifdef CCC_PORT
    Label_Shapes(0, 0);
#endif
    return 0;
}
}

void ModelClip_TransformPlane(Vec4 *out, Vec4 *plane, Vec4 *m)
{
    float depth;
    depth = plane->z;
    float len = plane->w;
    float ax = plane->x, y = plane->y, z = depth;
    float oz;
    float zw = len;
    float px = -(ax * zw), py = -(y * zw), pz = -(z * zw);
    len = sqrtf(ax * ax + y * y + z * z);
    float nx = ax / len, ny = y / len, nz = z / len;
    ax = px * m[0].x + py * m[1].x + pz * m[2].x + m[3].x;
    zw = px * m[0].y + py * m[1].y + pz * m[2].y + m[3].y;
    float tz = px * m[0].z + py * m[1].z + pz * m[2].z + m[3].z;
    float yy = m[1].y;
    px = nx * m[0].x + ny * m[1].x + nz * m[2].x;
    len = nx * m[0].y + yy * ny + nz * m[2].y;
    oz = nx * m[0].z + ny * m[1].z + nz * m[2].z;
    nx = sqrtf(px * px + len * len + oz * oz);
    out->x = px / nx;
    out->z = oz / nx;
    out->y = len / nx;
    out->w = -(out->x * ax + out->y * zw + out->z * tz);
}

typedef struct Dist {
    float f;
} Dist;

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

int ModelClip_ClipTriangle(Addr fmt, Plane *plane, int n, TexColorVertex *src)
{
    Dist dist[18];
    unsigned int count = 0;
    int buf = 0;
    unsigned int num = 3;
    int clipped = 0;
    Addr vtype = Model_GetVertexFormat((Model *)fmt, 0, 7);
    while (n-- > 0) {
        TexColorVertex *first = src;
        TexColorVertex *prev = 0;
        TexColorVertex *dst;
        if (n == 0)
            dst = g_ClipVertices;
        else
            dst = g_ClipBuffers[buf];
        int mask = 0;
        unsigned int k;
        TexColorVertex *vertex = src;
        for (k = 0; k < num; k++) {
            dist[k].f = (src[k].x * 0.1f * plane->v.x + src[k].y * 0.1f * plane->v.y + src[k].z * 0.1f * plane->v.z +
                            plane->v.w) *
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
                memcpy(mem, g_ClipVertices, size);
                sceGuDrawArray(GU_TRIANGLE_FAN, (void *)vtype, num, 0, mem);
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
        src = g_ClipBuffers[buf];
        num = count;
        count = 0;
        buf = (buf + 1) & 1;
        plane++;
    }
    if (clipped) {
        unsigned int size = num * sizeof(TexColorVertex);
        TexColorVertex *mem = (TexColorVertex *)sceGuGetMemory(size);
        memcpy(mem, g_ClipVertices, size);
        sceGuDrawArray(GU_TRIANGLE_FAN, (void *)vtype, num, 0, mem);
        return 0;
    }
    return 1;
}
