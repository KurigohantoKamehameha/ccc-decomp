#include "game/funcs.h"
#include "game/protos.h"
#include "game/vec.h"

typedef struct __attribute__((aligned(16))) M4 { Vec4A r[4]; } M4;
typedef struct View { M4 view; M4 rot; char pad80[0x190 - 0x80]; float dist; float depth; Vec3 corner[4]; } View;
extern View D_08B6C790;
extern float D_08A1F750;
void EffectCamera_GetView(M4 *);
void func_08998C74(M4 *, M4 *);
void EffectCamera_GetEye(Vec3 *);
void EffectCamera_GetTarget(Vec3 *);
float sceVfpuScalarAtan(float);
void sceVfpuMatrix4RotY(M4 *, M4 *, float);
float EffectCamera_GetNear(void);
void EffectCamera_GetVec2B0(Vec4A *);
float EffectCamera_GetFov(void);
float func_089994B8(float);
void func_08998788(Vec3 *, float, float, float);
void EffectContext_UpdateFrustum(void)
{
    M4 m;
    Vec3 eye;
    Vec3 at;
    Vec3 dir;
    Vec4A vp;
    Vec3 c[4];
    float aspect;
    float h;
    float w;
    int i;
    EffectCamera_GetView(&m);
    func_08998C74(&D_08B6C790.view, &m);
    D_08B6C790.view.r[3].x = 0.0f;
    D_08B6C790.view.r[3].y = 0.0f;
    D_08B6C790.view.r[3].z = 0.0f;
    D_08B6C790.view.r[3].w = 1.0f;
    EffectCamera_GetEye(&eye);
    EffectCamera_GetTarget(&at);
    Vfpu_Vec3Sub(&dir, &at, &eye);
    Vfpu_Mat4Identity(&D_08B6C790.rot);
    if (dir.x > 0.0f) {
        sceVfpuMatrix4RotY(&D_08B6C790.rot, &D_08B6C790.rot, -sceVfpuScalarAtan(dir.z / dir.x) - D_08A1F750 * 0.5f);
    } else if (dir.x < 0.0f) {
        sceVfpuMatrix4RotY(&D_08B6C790.rot, &D_08B6C790.rot, D_08A1F750 * 0.5f - sceVfpuScalarAtan(dir.z / dir.x));
    }
    D_08B6C790.rot.r[3].x = 0.0f;
    D_08B6C790.rot.r[3].y = 0.0f;
    D_08B6C790.rot.r[3].z = 0.0f;
    D_08B6C790.rot.r[3].w = 1.0f;
    D_08B6C790.dist = EffectCamera_GetNear();
    D_08B6C790.depth = 100.0f;
    EffectCamera_GetVec2B0(&vp);
    aspect = vp.z / vp.w;
    h = func_089994B8(EffectCamera_GetFov() * 1.5f * 0.5f) * 100.0f;
    w = -(h / aspect);
    h = -h;
    func_08998788(&c[0], D_08B6C790.dist, 0.0f, h);
    func_08998788(&c[1], -D_08B6C790.dist, 0.0f, h);
    func_08998788(&c[2], 0.0f, -D_08B6C790.dist, w);
    func_08998788(&c[3], 0.0f, D_08B6C790.dist, w);
    for (i = 0; i < 4; i++)
        func_08998788(&D_08B6C790.corner[i], c[i].x, c[i].y, c[i].z);
}
