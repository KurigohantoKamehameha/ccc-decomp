struct Vec3 { float x, y, z; };
struct __attribute__((aligned(16))) Vec4 { float x, y, z, w; };
struct __attribute__((aligned(16))) Mat4 { float m[4][4]; };
struct Vtx { float u, v; unsigned int color; float x, y, z; };
struct Quad { Vtx v[4]; };
struct Pool {
    char pad00[0x4EC0];
    Quad quads[0x7E];
    Mat4 mats[0x7E];
    Vec3 pos[0x7E];
    char padA368[0x5E8];
    Vec3 scale[0x7E];
    char padAF38[0x5E8];
    Vec3 rot[0x7E];
    unsigned char a[0x7E], r[0x7E], g[0x7E], b[0x7E];
};
extern Pool *D_08B6C970;
extern Vec3 D_08A2B430[4];
extern "C" {
void *memcpy(void *, const void *, unsigned int);
Mat4 *Vfpu_Mat4Identity(Mat4 *);
Mat4 *Vfpu_Mat4Mul(Mat4 *, const Mat4 *, const Mat4 *);
Mat4 *func_089478A0(Mat4 *, const Mat4 *, float);
Mat4 *func_089478D8(Mat4 *, const Mat4 *, float);
Mat4 *func_08947910(Mat4 *, const Mat4 *, float);
Mat4 *func_08947140(Mat4 *, const Mat4 *, float, float, float);
Vec4 *func_089989F8(Vec4 *, float, float, float, float);
Mat4 *func_08998CAC(Mat4 *, const Mat4 *, const Vec4 *);
}
extern "C" void func_08950F28()
{
    Vec4 center;
    Vec3 pts[4];
    Mat4 m;
    int i = 0;
    memcpy(pts, D_08A2B430, sizeof(pts));
    for (; i < 0x7E; i++) {
        Vfpu_Mat4Identity(&D_08B6C970->mats[i]);
        D_08B6C970->quads[i].v[0].color = D_08B6C970->quads[i].v[1].color = D_08B6C970->quads[i].v[2].color = D_08B6C970->quads[i].v[3].color = (D_08B6C970->a[i] & 0xFF) << 24 | (D_08B6C970->b[i] & 0xFF) << 16 | (D_08B6C970->g[i] & 0xFF) << 8 | (D_08B6C970->r[i] & 0xFF);
        func_089478A0(&D_08B6C970->mats[i], &D_08B6C970->mats[i], D_08B6C970->rot[i].x);
        func_089478D8(&D_08B6C970->mats[i], &D_08B6C970->mats[i], D_08B6C970->rot[i].y);
        func_08947910(&D_08B6C970->mats[i], &D_08B6C970->mats[i], D_08B6C970->rot[i].z);
        func_08947140(&D_08B6C970->mats[i], &D_08B6C970->mats[i], D_08B6C970->scale[i].x, D_08B6C970->scale[i].y, D_08B6C970->scale[i].z);
        func_089989F8(&center, D_08B6C970->pos[i].x, D_08B6C970->pos[i].y, D_08B6C970->pos[i].z, 0.0f);
        func_08998CAC(&D_08B6C970->mats[i], &D_08B6C970->mats[i], &center);
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[0].x;
        m.m[3][1] = pts[0].y;
        m.m[3][2] = pts[0].z;
        Vfpu_Mat4Mul(&m, &D_08B6C970->mats[i], &m);
        D_08B6C970->quads[i].v[0].x = m.m[3][0];
        D_08B6C970->quads[i].v[0].y = m.m[3][1];
        D_08B6C970->quads[i].v[0].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[1].x;
        m.m[3][1] = pts[1].y;
        m.m[3][2] = pts[1].z;
        Vfpu_Mat4Mul(&m, &D_08B6C970->mats[i], &m);
        D_08B6C970->quads[i].v[1].x = m.m[3][0];
        D_08B6C970->quads[i].v[1].y = m.m[3][1];
        D_08B6C970->quads[i].v[1].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[2].x;
        m.m[3][1] = pts[2].y;
        m.m[3][2] = pts[2].z;
        Vfpu_Mat4Mul(&m, &D_08B6C970->mats[i], &m);
        D_08B6C970->quads[i].v[2].x = m.m[3][0];
        D_08B6C970->quads[i].v[2].y = m.m[3][1];
        D_08B6C970->quads[i].v[2].z = m.m[3][2];
        Vfpu_Mat4Identity(&m);
        m.m[3][0] = pts[3].x;
        m.m[3][1] = pts[3].y;
        m.m[3][2] = pts[3].z;
        Vfpu_Mat4Mul(&m, &D_08B6C970->mats[i], &m);
        D_08B6C970->quads[i].v[3].x = m.m[3][0];
        D_08B6C970->quads[i].v[3].y = m.m[3][1];
        D_08B6C970->quads[i].v[3].z = m.m[3][2];
    }
}
