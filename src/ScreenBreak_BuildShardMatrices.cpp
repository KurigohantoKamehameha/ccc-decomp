#include "game/vec.h"

struct Vtx { float u, v; unsigned int color; float x, y, z; };
struct Shard { Vtx v[8]; };
struct Pool {
    Shard shards[0x69];
    char pad4EC0[0x2F40];
    Mat44A mats[0x7E];
    char pad9D80[0xBD0];
    Vec3 scale[0x7E];
    char padAF38[0x5E8];
    Vec3 rot[0x7E];
    unsigned char a[0x7E], r[0x7E], g[0x7E], b[0x7E];
};
extern Pool *D_08B6C970;
extern Vec3 D_08A2B4A8[6];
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
extern "C" void ScreenBreak_BuildShardMatrices()
{
    Vec4A center;
    Vec3 pts[6];
    Mat44A m;
    int i = 0;
    memcpy(pts, D_08A2B4A8, sizeof(pts));
    for (; i < 0x69; i++) {
        Vfpu_Mat4Identity(&D_08B6C970->mats[i]);
        D_08B6C970->shards[i].v[0].color = D_08B6C970->shards[i].v[1].color = D_08B6C970->shards[i].v[2].color = D_08B6C970->shards[i].v[3].color = D_08B6C970->shards[i].v[4].color = D_08B6C970->shards[i].v[5].color = D_08B6C970->shards[i].v[6].color = D_08B6C970->shards[i].v[7].color = (D_08B6C970->a[i] & 0xFF) << 24 | (D_08B6C970->b[i] & 0xFF) << 16 | (D_08B6C970->g[i] & 0xFF) << 8 | (D_08B6C970->r[i] & 0xFF);
        Mat4_ScaleRow0(&D_08B6C970->mats[i], &D_08B6C970->mats[i], D_08B6C970->rot[i].x);
        Mat4_ScaleRow1(&D_08B6C970->mats[i], &D_08B6C970->mats[i], D_08B6C970->rot[i].y);
        Mat4_ScaleRow2(&D_08B6C970->mats[i], &D_08B6C970->mats[i], D_08B6C970->rot[i].z);
        Mat4_RotateYXZ(&D_08B6C970->mats[i], &D_08B6C970->mats[i], D_08B6C970->scale[i].x, D_08B6C970->scale[i].y, D_08B6C970->scale[i].z);
        func_089989F8(&center, D_08B6C970->shards[i].v[0].x, D_08B6C970->shards[i].v[0].y, D_08B6C970->shards[i].v[0].z, 0.0f);
        func_08998CAC(&D_08B6C970->mats[i], &D_08B6C970->mats[i], &center);
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[0].x;
        m.m[3][1] = pts[0].y;
        m.m[3][2] = pts[0].z;
        Vfpu_Mat4Mul(&m, &D_08B6C970->mats[i], &m);
        D_08B6C970->shards[i].v[1].x = m.m[3][0];
        D_08B6C970->shards[i].v[1].y = m.m[3][1];
        D_08B6C970->shards[i].v[1].z = m.m[3][2];
        D_08B6C970->shards[i].v[7].x = m.m[3][0];
        D_08B6C970->shards[i].v[7].y = m.m[3][1];
        D_08B6C970->shards[i].v[7].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[1].x;
        m.m[3][1] = pts[1].y;
        m.m[3][2] = pts[1].z;
        Vfpu_Mat4Mul(&m, &D_08B6C970->mats[i], &m);
        D_08B6C970->shards[i].v[2].x = m.m[3][0];
        D_08B6C970->shards[i].v[2].y = m.m[3][1];
        D_08B6C970->shards[i].v[2].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[2].x;
        m.m[3][1] = pts[2].y;
        m.m[3][2] = pts[2].z;
        Vfpu_Mat4Mul(&m, &D_08B6C970->mats[i], &m);
        D_08B6C970->shards[i].v[3].x = m.m[3][0];
        D_08B6C970->shards[i].v[3].y = m.m[3][1];
        D_08B6C970->shards[i].v[3].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[3].x;
        m.m[3][1] = pts[3].y;
        m.m[3][2] = pts[3].z;
        Vfpu_Mat4Mul(&m, &D_08B6C970->mats[i], &m);
        D_08B6C970->shards[i].v[4].x = m.m[3][0];
        D_08B6C970->shards[i].v[4].y = m.m[3][1];
        D_08B6C970->shards[i].v[4].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[4].x;
        m.m[3][1] = pts[4].y;
        m.m[3][2] = pts[4].z;
        Vfpu_Mat4Mul(&m, &D_08B6C970->mats[i], &m);
        D_08B6C970->shards[i].v[5].x = m.m[3][0];
        D_08B6C970->shards[i].v[5].y = m.m[3][1];
        D_08B6C970->shards[i].v[5].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[5].x;
        m.m[3][1] = pts[5].y;
        m.m[3][2] = pts[5].z;
        Vfpu_Mat4Mul(&m, &D_08B6C970->mats[i], &m);
        D_08B6C970->shards[i].v[6].x = m.m[3][0];
        D_08B6C970->shards[i].v[6].y = m.m[3][1];
        D_08B6C970->shards[i].v[6].z = m.m[3][2];
    }
}
