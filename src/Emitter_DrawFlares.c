#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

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
extern Global g_EffectWorkBuffer;
extern void *sceGeEdramGetAddr(void);
extern void *KeyAnim_GetKey(void *, int, int);
extern void sceVfpuOrthoMatrix(Mat44A *, float, float, float, float, float, float);
extern void sceGuSetMatrix(int, Mat44A *);
extern void func_089994E4(Mat44A *, Vec3WA *, Vec3WA *, Vec3WA *);
extern void sceGuEnable(int);
extern void sceGuDepthMask(int);
extern void func_0899699C(int);
extern void EffectPack_BindTexture(void *, int, int, void *);
extern void func_08996FA8(int);
extern void sceGuDrawArray(int, int, int, void *, void *);
void Emitter_DrawFlares(Obj0 *s0, void *s1) {
    unsigned int edram = (unsigned int)sceGeEdramGetAddr();
    int v = (edram + (int)g_EffectWorkBuffer.f394 + (int)g_EffectWorkBuffer.f390 + 0x883C0) & 0xFFFF;
    unsigned short *p = (unsigned short *)KeyAnim_GetKey(s0->f0C, 0x1C, 0);
    if (*p != 0 && v >= *p) {
        g_EffectWorkBuffer.f39C &= ~1;
    }
    if (g_EffectWorkBuffer.f39C & 1) {
        Mat44A proj;
        Mat44A view;
        Vec3WA at;
        Vec3WA eye;
        Vec3WA up;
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
        for (i = 0; i < g_EffectWorkBuffer.f40; i++) {
            short *q = (short *)KeyAnim_GetKey(s0->f14, 0xC, i);
            EffectPack_BindTexture(s1, q[4], 0, s0->fF4);
            func_08996FA8(g_EffectWorkBuffer.f364[i]);
            sceGuDrawArray(4, vtype, 4, 0, &g_EffectWorkBuffer.f44[i]);
        }
        func_0899699C(9);
        sceGuDepthMask(0);
    }
}
