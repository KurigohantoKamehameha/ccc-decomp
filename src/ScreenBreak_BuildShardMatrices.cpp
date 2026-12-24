#include "game/screen_break.h"
#include "game/vec.h"

extern ScreenBreak g_ScreenBreak;
extern Vec3 D_08A2B4A8[6];
extern "C" {
void *memcpy(void *, const void *, unsigned int);
Mat44A *Vfpu_Mat4Identity(Mat44A *);
Mat44A *Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
Mat44A *Mat4_ScaleRow0(Mat44A *, const Mat44A *, float);
Mat44A *Mat4_ScaleRow1(Mat44A *, const Mat44A *, float);
Mat44A *Mat4_ScaleRow2(Mat44A *, const Mat44A *, float);
Mat44A *Mat4_RotateYXZ(Mat44A *, const Mat44A *, float, float, float);
Vec4A *Vfpu_Vec4Set(Vec4A *, float, float, float, float);
Mat44A *Vfpu_Mat4Translate(Mat44A *, const Mat44A *, const Vec4A *);
}

extern "C" void ScreenBreak_BuildShardMatrices(int arg0)
{
    Vec4A center;
    Vec3 pts[6];
    Mat44A m;
    int i = 0;
    memcpy(pts, D_08A2B4A8, sizeof(pts));
    for (; i < 0x69; i++) {
        Vfpu_Mat4Identity(&g_ScreenBreak.work->matrices[i]);
        g_ScreenBreak.work->shards[i].v[0].color = g_ScreenBreak.work->shards[i].v[1].color =
            g_ScreenBreak.work->shards[i].v[2].color = g_ScreenBreak.work->shards[i].v[3].color =
                g_ScreenBreak.work->shards[i].v[4].color = g_ScreenBreak.work->shards[i].v[5].color =
                    g_ScreenBreak.work->shards[i].v[6].color = g_ScreenBreak.work->shards[i].v[7].color =
                        (g_ScreenBreak.work->alpha[i] & 0xFF) << 24 | (g_ScreenBreak.work->blue[i] & 0xFF) << 16 |
                        (g_ScreenBreak.work->green[i] & 0xFF) << 8 | (g_ScreenBreak.work->red[i] & 0xFF);
        Mat4_ScaleRow0(
            &g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i], g_ScreenBreak.work->scale[i].x);
        Mat4_ScaleRow1(
            &g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i], g_ScreenBreak.work->scale[i].y);
        Mat4_ScaleRow2(
            &g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i], g_ScreenBreak.work->scale[i].z);
        Mat4_RotateYXZ(&g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i],
            g_ScreenBreak.work->rotation[i].x, g_ScreenBreak.work->rotation[i].y, g_ScreenBreak.work->rotation[i].z);
        Vfpu_Vec4Set(&center, g_ScreenBreak.work->shards[i].v[0].x, g_ScreenBreak.work->shards[i].v[0].y,
            g_ScreenBreak.work->shards[i].v[0].z, 0.0f);
        Vfpu_Mat4Translate(&g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i], &center);
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[0].x;
        m.m[3][1] = pts[0].y;
        m.m[3][2] = pts[0].z;
        Vfpu_Mat4Mul(&m, &g_ScreenBreak.work->matrices[i], &m);
        g_ScreenBreak.work->shards[i].v[1].x = m.m[3][0];
        g_ScreenBreak.work->shards[i].v[1].y = m.m[3][1];
        g_ScreenBreak.work->shards[i].v[1].z = m.m[3][2];
        g_ScreenBreak.work->shards[i].v[7].x = m.m[3][0];
        g_ScreenBreak.work->shards[i].v[7].y = m.m[3][1];
        g_ScreenBreak.work->shards[i].v[7].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[1].x;
        m.m[3][1] = pts[1].y;
        m.m[3][2] = pts[1].z;
        Vfpu_Mat4Mul(&m, &g_ScreenBreak.work->matrices[i], &m);
        g_ScreenBreak.work->shards[i].v[2].x = m.m[3][0];
        g_ScreenBreak.work->shards[i].v[2].y = m.m[3][1];
        g_ScreenBreak.work->shards[i].v[2].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[2].x;
        m.m[3][1] = pts[2].y;
        m.m[3][2] = pts[2].z;
        Vfpu_Mat4Mul(&m, &g_ScreenBreak.work->matrices[i], &m);
        g_ScreenBreak.work->shards[i].v[3].x = m.m[3][0];
        g_ScreenBreak.work->shards[i].v[3].y = m.m[3][1];
        g_ScreenBreak.work->shards[i].v[3].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[3].x;
        m.m[3][1] = pts[3].y;
        m.m[3][2] = pts[3].z;
        Vfpu_Mat4Mul(&m, &g_ScreenBreak.work->matrices[i], &m);
        g_ScreenBreak.work->shards[i].v[4].x = m.m[3][0];
        g_ScreenBreak.work->shards[i].v[4].y = m.m[3][1];
        g_ScreenBreak.work->shards[i].v[4].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[4].x;
        m.m[3][1] = pts[4].y;
        m.m[3][2] = pts[4].z;
        Vfpu_Mat4Mul(&m, &g_ScreenBreak.work->matrices[i], &m);
        g_ScreenBreak.work->shards[i].v[5].x = m.m[3][0];
        g_ScreenBreak.work->shards[i].v[5].y = m.m[3][1];
        g_ScreenBreak.work->shards[i].v[5].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[5].x;
        m.m[3][1] = pts[5].y;
        m.m[3][2] = pts[5].z;
        Vfpu_Mat4Mul(&m, &g_ScreenBreak.work->matrices[i], &m);
        g_ScreenBreak.work->shards[i].v[6].x = m.m[3][0];
        g_ScreenBreak.work->shards[i].v[6].y = m.m[3][1];
        g_ScreenBreak.work->shards[i].v[6].z = m.m[3][2];
    }
}
