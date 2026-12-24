#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"
#include "game/emitter.h"

extern "C" {
typedef struct Strip
{
    char pad00[0x50];
} Strip;

typedef struct Global
{
    char pad00[0x40];
    unsigned char count;
    unsigned char pad41[3];
    Strip strips[10];
    int colors[11];
    float screenX;
    float screenY;
    int f398;
    signed char flags;
} Global;

extern Global g_EffectWorkBuffer;
extern void *sceGeEdramGetAddr(void);
extern void *KeyAnim_GetKey(void *, int, int);
extern void sceVfpuOrthoMatrix(Mat44A *, float, float, float, float, float, float);
extern void sceGuSetMatrix(int, Mat44A *);
extern void Vfpu_Mat4LookAt(Mat44A *, Vec3WA *, Vec3WA *, Vec3WA *);
extern void sceGuEnable(int);
extern void sceGuDepthMask(int);
extern void sceGuDisable(int);
extern void EffectPack_BindTexture(void *, int, int, void *);
extern void sceGuColor(int);
extern void sceGuDrawArray(int, int, int, void *, void *);

void Emitter_DrawFlares(Emitter *s0, void *s1)
{
    unsigned int edram = (unsigned int)sceGeEdramGetAddr();
    int v = (edram + (int)g_EffectWorkBuffer.screenY + (int)g_EffectWorkBuffer.screenX + 0x883C0) & 0xFFFF;
    unsigned short *p = (unsigned short *)KeyAnim_GetKey((void *)s0->directionKeys, 0x1C, 0);
    if (*p != 0 && v >= *p) {
        g_EffectWorkBuffer.flags &= ~1;
    }
    if (g_EffectWorkBuffer.flags & 1) {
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
        Vfpu_Mat4LookAt(&view, &eye, &at, &up);
        sceGuSetMatrix(1, &view);
        sceGuEnable(9);
        sceGuDepthMask(1);
        sceGuDisable(1);
        for (i = 0; i < g_EffectWorkBuffer.count; i++) {
            short *q = (short *)KeyAnim_GetKey(s0->textureKeys, 0xC, i);
            EffectPack_BindTexture(s1, q[4], 0, (void *)s0->textureWrap);
            sceGuColor(g_EffectWorkBuffer.colors[i]);
            sceGuDrawArray(4, vtype, 4, 0, &g_EffectWorkBuffer.strips[i]);
        }
        sceGuDisable(9);
        sceGuDepthMask(0);
    }
}
}
