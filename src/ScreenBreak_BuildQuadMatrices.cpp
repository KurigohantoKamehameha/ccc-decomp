#include "game/vec.h"

struct Vtx { float u, v; unsigned int color; float x, y, z; };
struct Quad { Vtx v[4]; };
struct Pool {
    char pad00[0x4EC0];
    Quad quads[0x7E];
    Mat44A mats[0x7E];
    Vec3 pos[0x7E];
    char padA368[0x5E8];
    Vec3 scale[0x7E];
    char padAF38[0x5E8];
    Vec3 rot[0x7E];
    unsigned char a[0x7E], r[0x7E], g[0x7E], b[0x7E];
};
extern Pool *g_ScreenBreak;
extern Vec3 D_08A2B430[4];
extern "C" {
void *memcpy(void *, const void *, unsigned int);
Mat44A *Vfpu_Mat4Identity(Mat44A *);
Mat44A *Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
Mat44A *Mat4_ScaleRow0(Mat44A *, const Mat44A *, float);
Mat44A *Mat4_ScaleRow1(Mat44A *, const Mat44A *, float);
Mat44A *Mat4_ScaleRow2(Mat44A *, const Mat44A *, float);
Mat44A *Mat4_RotateYXZ(Mat44A *, const Mat44A *, float, float, float);
Vec4A *func_089989F8(Vec4A *, float, float, float, float);
Mat44A *func_08998CAC(Mat44A *, const Mat44A *, const Vec4A *);
}
extern "C" void ScreenBreak_BuildQuadMatrices()
{
    Vec4A center;
    Vec3 pts[4];
    Mat44A m;
    int i = 0;
    memcpy(pts, D_08A2B430, sizeof(pts));
    for (; i < 0x7E; i++) {
        Vfpu_Mat4Identity(&g_ScreenBreak->mats[i]);
        g_ScreenBreak->quads[i].v[0].color = g_ScreenBreak->quads[i].v[1].color = g_ScreenBreak->quads[i].v[2].color = g_ScreenBreak->quads[i].v[3].color = (g_ScreenBreak->a[i] & 0xFF) << 24 | (g_ScreenBreak->b[i] & 0xFF) << 16 | (g_ScreenBreak->g[i] & 0xFF) << 8 | (g_ScreenBreak->r[i] & 0xFF);
        Mat4_ScaleRow0(&g_ScreenBreak->mats[i], &g_ScreenBreak->mats[i], g_ScreenBreak->rot[i].x);
        Mat4_ScaleRow1(&g_ScreenBreak->mats[i], &g_ScreenBreak->mats[i], g_ScreenBreak->rot[i].y);
        Mat4_ScaleRow2(&g_ScreenBreak->mats[i], &g_ScreenBreak->mats[i], g_ScreenBreak->rot[i].z);
        Mat4_RotateYXZ(&g_ScreenBreak->mats[i], &g_ScreenBreak->mats[i], g_ScreenBreak->scale[i].x, g_ScreenBreak->scale[i].y, g_ScreenBreak->scale[i].z);
        func_089989F8(&center, g_ScreenBreak->pos[i].x, g_ScreenBreak->pos[i].y, g_ScreenBreak->pos[i].z, 0.0f);
        func_08998CAC(&g_ScreenBreak->mats[i], &g_ScreenBreak->mats[i], &center);
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[0].x;
        m.m[3][1] = pts[0].y;
        m.m[3][2] = pts[0].z;
        Vfpu_Mat4Mul(&m, &g_ScreenBreak->mats[i], &m);
        g_ScreenBreak->quads[i].v[0].x = m.m[3][0];
        g_ScreenBreak->quads[i].v[0].y = m.m[3][1];
        g_ScreenBreak->quads[i].v[0].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[1].x;
        m.m[3][1] = pts[1].y;
        m.m[3][2] = pts[1].z;
        Vfpu_Mat4Mul(&m, &g_ScreenBreak->mats[i], &m);
        g_ScreenBreak->quads[i].v[1].x = m.m[3][0];
        g_ScreenBreak->quads[i].v[1].y = m.m[3][1];
        g_ScreenBreak->quads[i].v[1].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[2].x;
        m.m[3][1] = pts[2].y;
        m.m[3][2] = pts[2].z;
        Vfpu_Mat4Mul(&m, &g_ScreenBreak->mats[i], &m);
        g_ScreenBreak->quads[i].v[2].x = m.m[3][0];
        g_ScreenBreak->quads[i].v[2].y = m.m[3][1];
        g_ScreenBreak->quads[i].v[2].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[3].x;
        m.m[3][1] = pts[3].y;
        m.m[3][2] = pts[3].z;
        Vfpu_Mat4Mul(&m, &g_ScreenBreak->mats[i], &m);
        g_ScreenBreak->quads[i].v[3].x = m.m[3][0];
        g_ScreenBreak->quads[i].v[3].y = m.m[3][1];
        g_ScreenBreak->quads[i].v[3].z = m.m[3][2];
    }
}
