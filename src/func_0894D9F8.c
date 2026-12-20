#include "game/funcs.h"
#include "game/protos.h"
typedef struct __attribute__((aligned(16))) {
    float m[4][4];
} Mat4;
typedef struct __attribute__((aligned(16))) {
    float x, y, z;
    int w;
} Vec3W;
typedef struct {
    char pad00[0x50];
} Strip;
typedef struct {
    char pad00[0x40];
    unsigned char f40;
    unsigned char pad41[3];
    Strip f44[10];
    int f364[11];
    float f390;
    float f394;
    int f398;
    signed char f39C;
} Global;
typedef struct {
    char pad00[0xC];
    void *f0C;
    int f10;
    void *f14;
    char pad18[0xDC];
    void *fF4;
} Obj0;
extern Global D_08AF08FC;
extern void *sceGeEdramGetAddr(void);
extern void *func_089441FC(void *, int, int);
extern void sceVfpuOrthoMatrix(Mat4 *, float, float, float, float, float, float);
extern void sceGuSetMatrix(int, Mat4 *);
extern void func_089994E4(Mat4 *, Vec3W *, Vec3W *, Vec3W *);
extern void sceGuEnable(int);
extern void sceGuDepthMask(int);
extern void func_0899699C(int);
extern void func_08953420(void *, int, int, void *);
extern void func_08996FA8(int);
extern void sceGuDrawArray(int, int, int, void *, void *);
void func_0894D9F8(Obj0 *s0, void *s1) {
    unsigned int edram = (unsigned int)sceGeEdramGetAddr();
    int v = (edram + (int)D_08AF08FC.f394 + (int)D_08AF08FC.f390 + 0x883C0) & 0xFFFF;
    unsigned short *p = (unsigned short *)func_089441FC(s0->f0C, 0x1C, 0);
    if (*p != 0 && v >= *p) {
        D_08AF08FC.f39C &= ~1;
    }
    if (D_08AF08FC.f39C & 1) {
        Mat4 proj;
        Mat4 view;
        Vec3W at;
        Vec3W eye;
        Vec3W up;
        int vtype = 0x183;
        int i;
        at.x = 0.0f;
        at.y = 0.0f;
        at.z = 0.0f;
        at.w = 0;
        eye.x = 0.0f;
        eye.y = 0.0f;
        eye.z = 1.0f;
        eye.w = 0;
        up.x = 0.0f;
        up.y = 1.0f;
        up.z = 0.0f;
        up.w = 0;
        Vfpu_Mat4Identity(&proj);
        sceVfpuOrthoMatrix(&proj, 0.0f, 480.0f, 272.0f, 0.0f, 0.01f, 3000.0f);
        sceGuSetMatrix(0, &proj);
        Vfpu_Mat4Identity(&view);
        func_089994E4(&view, &eye, &at, &up);
        sceGuSetMatrix(1, &view);
        sceGuEnable(9);
        sceGuDepthMask(1);
        func_0899699C(1);
        for (i = 0; i < D_08AF08FC.f40; i++) {
            short *q = (short *)func_089441FC(s0->f14, 0xC, i);
            func_08953420(s1, q[4], 0, s0->fF4);
            func_08996FA8(D_08AF08FC.f364[i]);
            sceGuDrawArray(4, vtype, 4, 0, &D_08AF08FC.f44[i]);
        }
        func_0899699C(9);
        sceGuDepthMask(0);
    }
}
