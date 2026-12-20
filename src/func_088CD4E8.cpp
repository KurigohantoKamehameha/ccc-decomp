extern "C" {

typedef struct __attribute__((aligned(16))) {
    float m[4][4];
} Mat4;
typedef struct __attribute__((aligned(16))) {
    float x, y, z;
    int w;
} Vec3W;
struct Actor {
    char pad00[0x430];
    Mat4 f430;
    char pad470[0x1794];
    virtual void v0();
    virtual void v1();
};
typedef struct {
    char pad00[0x50];
    float f50;
    float f54;
    float f58;
    float f5C;
    Vec3W f60;
    float f70;
    unsigned char f74;
} Obj;
typedef struct {
    int f00;
    int f04;
    int f08;
} Save;
extern Save g_Save;
extern Actor *Actor_FindById(int);
extern void Vfpu_Mat4Identity(Mat4 *);
extern void sceVfpuOrthoMatrix(Mat4 *, float, float, float, float, float, float);
extern void sceGuSetMatrix(int, Mat4 *);
extern void func_089994E4(Mat4 *, Vec3W *, Vec3W *, Vec3W *);
extern void Vfpu_Mat4Mul(Mat4 *, Mat4 *, Mat4 *);
extern void sceVfpuMatrix4RotY(Mat4 *, Mat4 *, float);
extern void func_08998CAC(Mat4 *, Mat4 *, Vec3W *);
void func_088CD4E8(Obj *s) {
    if (!s->f74) {
        return;
    }
    int id = g_Save.f08;
    if (id == -1) {
        return;
    }
    Actor *a = Actor_FindById(id);
    if (!a) {
        return;
    }
    Mat4 world;
    Mat4 proj;
    Mat4 view;
    Vec3W at;
    Vec3W eye;
    Vec3W up;
    Mat4 scale;
    at.w = 0;
    at.x = 0.0f;
    at.y = 0.0f;
    at.z = 0.0f;
    eye.x = 0.0f;
    eye.y = 0.0f;
    eye.z = 1.0f;
    eye.w = 0;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    up.w = 0;
    Vfpu_Mat4Identity(&proj);
    sceVfpuOrthoMatrix(&proj, 0.0f, 480.0f, 0.0f, 272.0f, -500.0f, 500.0f);
    sceGuSetMatrix(0, &proj);
    Vfpu_Mat4Identity(&view);
    func_089994E4(&view, &eye, &at, &up);
    sceGuSetMatrix(1, &view);
    Vfpu_Mat4Identity(&world);
    Vfpu_Mat4Identity(&scale);
    scale.m[0][0] = s->f50;
    scale.m[1][1] = s->f54;
    scale.m[2][2] = s->f58;
    Vfpu_Mat4Mul(&world, &world, &scale);
    sceVfpuMatrix4RotY(&world, &world, s->f70);
    func_08998CAC(&world, &world, &s->f60);
    a->f430 = world;
    a->v1();
}

}
