#include "game/chara_viewer.h"
#include "game/funcs.h"
#include "game/protos.h"
#include "game/save.h"
#include "game/vec.h"
#include "game/actor_funcs.h"

extern "C" {
struct ViewerActor {
    char pad00[0x430];
    Mat44A matrix;
    char pad470[0x1794];
    virtual void v0();
    virtual void v1();
};

extern void sceVfpuOrthoMatrix(Mat44A *, float, float, float, float, float, float);
extern void sceGuSetMatrix(int, Mat44A *);
extern void Vfpu_Mat4LookAt(Mat44A *, Vec3WA *, Vec3WA *, Vec3WA *);
extern void sceVfpuMatrix4RotY(Mat44A *, Mat44A *, float);
extern void Vfpu_Mat4Translate(Mat44A *, Mat44A *, Vec3WA *);

void CharaViewer_Draw(CharaViewer *charaViewer)
{
    if (!charaViewer->active) {
        return;
    }
    int id = g_Save.playerId;
    if (id == -1) {
        return;
    }
    Actor *a = Actor_FindById(id);
    if (!a) {
        return;
    }
    Mat44A world;
    Mat44A proj;
    Mat44A view;
    Vec3WA at;
    Vec3WA eye;
    Vec3WA up;
    Mat44A scale;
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
    Vfpu_Mat4LookAt(&view, &eye, &at, &up);
    sceGuSetMatrix(1, &view);
    Vfpu_Mat4Identity(&world);
    Vfpu_Mat4Identity(&scale);
    scale.m[0][0] = charaViewer->scaleX;
    scale.m[1][1] = charaViewer->scaleY;
    scale.m[2][2] = charaViewer->scaleZ;
    Vfpu_Mat4Mul(&world, &world, &scale);
    sceVfpuMatrix4RotY(&world, &world, charaViewer->angle);
    Vfpu_Mat4Translate(&world, &world, ((Vec3WA *)&charaViewer->x));
    ((ViewerActor *)a)->matrix = world;
    ((ViewerActor *)a)->v1();
}
}
