#include "game/screen_break.h"
#include "game/vec.h"
#include "game/mat4_funcs.h"
#include "game/screen_break_funcs.h"
#include "game/libc_funcs.h"
#include "game/screen_break_globals.h"

extern Vec3 g_BreakShardPoints[6];
extern "C" {
Mat44A *Vfpu_Mat4Identity(Mat44A *);
Mat44A *Vfpu_Mat4Mul(Mat44A *, const Mat44A *, const Mat44A *);
Vec4A *Vfpu_Vec4Set(Vec4A *, float, float, float, float);
Mat44A *Vfpu_Mat4Translate(Mat44A *, const Mat44A *, const Vec4A *);
}

void ScreenBreak_BuildShardMatrices(int arg0)
{
    Vec4A center;
    Vec3 points[6];
    Mat44A matrix;
    int i = 0;
    memcpy(points, g_BreakShardPoints, sizeof(points));
    for (; i < 0x69; i++) {
        Vfpu_Mat4Identity(&g_ScreenBreak.work->matrices[i]);
        g_ScreenBreak.work->shards[i].v[0].color = g_ScreenBreak.work->shards[i].v[1].color =
            g_ScreenBreak.work->shards[i].v[2].color = g_ScreenBreak.work->shards[i].v[3].color =
                g_ScreenBreak.work->shards[i].v[4].color = g_ScreenBreak.work->shards[i].v[5].color =
                    g_ScreenBreak.work->shards[i].v[6].color = g_ScreenBreak.work->shards[i].v[7].color =
                        (g_ScreenBreak.work->alpha[i] & 0xFF) << 24 | (g_ScreenBreak.work->blue[i] & 0xFF) << 16 |
                        (g_ScreenBreak.work->green[i] & 0xFF) << 8 | (g_ScreenBreak.work->red[i] & 0xFF);
        Mat4_ScaleRow0(
            (Mat4 *)&g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i], g_ScreenBreak.work->scale[i].x);
        Mat4_ScaleRow1(
            (Mat4 *)&g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i], g_ScreenBreak.work->scale[i].y);
        Mat4_ScaleRow2(
            (Mat4 *)&g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i], g_ScreenBreak.work->scale[i].z);
        Mat4_RotateYXZ((Mat4 *)&g_ScreenBreak.work->matrices[i], (Mat4 *)&g_ScreenBreak.work->matrices[i],
            g_ScreenBreak.work->rotation[i].x, g_ScreenBreak.work->rotation[i].y, g_ScreenBreak.work->rotation[i].z);
        Vfpu_Vec4Set(&center, g_ScreenBreak.work->shards[i].v[0].x, g_ScreenBreak.work->shards[i].v[0].y,
            g_ScreenBreak.work->shards[i].v[0].z, 0.0f);
        Vfpu_Mat4Translate(&g_ScreenBreak.work->matrices[i], &g_ScreenBreak.work->matrices[i], &center);
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[0].x;
        matrix.m[3][1] = points[0].y;
        matrix.m[3][2] = points[0].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[1].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[1].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[1].z = matrix.m[3][2];
        g_ScreenBreak.work->shards[i].v[7].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[7].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[7].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[1].x;
        matrix.m[3][1] = points[1].y;
        matrix.m[3][2] = points[1].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[2].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[2].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[2].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[2].x;
        matrix.m[3][1] = points[2].y;
        matrix.m[3][2] = points[2].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[3].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[3].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[3].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[3].x;
        matrix.m[3][1] = points[3].y;
        matrix.m[3][2] = points[3].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[4].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[4].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[4].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[4].x;
        matrix.m[3][1] = points[4].y;
        matrix.m[3][2] = points[4].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[5].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[5].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[5].z = matrix.m[3][2];
        Vfpu_Mat4Identity(&matrix);
        matrix.m[3][0] = points[5].x;
        matrix.m[3][1] = points[5].y;
        matrix.m[3][2] = points[5].z;
        Vfpu_Mat4Mul(&matrix, &g_ScreenBreak.work->matrices[i], &matrix);
        g_ScreenBreak.work->shards[i].v[6].x = matrix.m[3][0];
        g_ScreenBreak.work->shards[i].v[6].y = matrix.m[3][1];
        g_ScreenBreak.work->shards[i].v[6].z = matrix.m[3][2];
    }
}
