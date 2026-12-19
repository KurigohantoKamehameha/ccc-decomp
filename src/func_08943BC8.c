typedef struct V3 { float x, y, z; } V3;
typedef struct __attribute__((aligned(16))) V4 { float x, y, z, w; } V4;
typedef struct __attribute__((aligned(16))) M4 { V4 r[4]; } M4;
typedef struct View { M4 view; M4 rot; char pad80[0x190 - 0x80]; float dist; float depth; V3 corner[4]; } View;
extern View D_08B6C790;
extern float D_08A1F750;
void func_089407B4(M4 *);
void func_08998C74(M4 *, M4 *);
void func_08940968(V3 *);
void func_089409C8(V3 *);
void Vfpu_Vec3Sub(V3 *, V3 *, V3 *);
void Vfpu_Mat4Identity(M4 *);
float sceVfpuScalarAtan(float);
void sceVfpuMatrix4RotY(M4 *, M4 *, float);
float func_08940908(void);
void func_08940888(V4 *);
float func_089408CC(void);
float func_089994B8(float);
void func_08998788(V3 *, float, float, float);
void func_08943BC8(void)
{
    M4 m;
    V3 eye;
    V3 at;
    V3 dir;
    V4 vp;
    V3 c[4];
    float aspect;
    float h;
    float w;
    int i;
    func_089407B4(&m);
    func_08998C74(&D_08B6C790.view, &m);
    D_08B6C790.view.r[3].x = 0.0f;
    D_08B6C790.view.r[3].y = 0.0f;
    D_08B6C790.view.r[3].z = 0.0f;
    D_08B6C790.view.r[3].w = 1.0f;
    func_08940968(&eye);
    func_089409C8(&at);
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
    D_08B6C790.dist = func_08940908();
    D_08B6C790.depth = 100.0f;
    func_08940888(&vp);
    aspect = vp.z / vp.w;
    h = func_089994B8(func_089408CC() * 1.5f * 0.5f) * 100.0f;
    w = -(h / aspect);
    h = -h;
    func_08998788(&c[0], D_08B6C790.dist, 0.0f, h);
    func_08998788(&c[1], -D_08B6C790.dist, 0.0f, h);
    func_08998788(&c[2], 0.0f, -D_08B6C790.dist, w);
    func_08998788(&c[3], 0.0f, D_08B6C790.dist, w);
    for (i = 0; i < 4; i++)
        func_08998788(&D_08B6C790.corner[i], c[i].x, c[i].y, c[i].z);
}
