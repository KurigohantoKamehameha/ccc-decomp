#include "game/funcs.h"
#include "game/stl.h"
#include "game/vec.h"
struct Model;

extern "C" {
struct CameraHead {
    int dirty;
    int left;
    int top;
};

void Camera_Ctor(CameraHead *);
void Camera_SetWidth(CameraHead *, int);
void Camera_SetHeight(CameraHead *, int);
void Camera_SetUp(CameraHead *, Vec4 *);
}

struct Fx {
    unsigned int flags;
    int model;
    int mesh;
    int pad;
    CameraHead camera;
    char pad1C[0x2E0 - 0x1C];
    int copyList;
    void *texture;
    char pad2E8[8];

    Fx() { Camera_Ctor(&camera); }
};

extern "C" {
extern char D_089BE4D8[];
extern char D_089BE4E4[];
int Model_FindMesh(int, const char *);
int Shadow_BuildCopyList(int);
int Size_Align16OrFail(int);
int Edram_GetFreeSize(void);
void *Edram_New(int, const char *, int);

void *Shadow_Create(Model *owner)
{
    Vec4 up;
    up.x = 0.0f;
    up.y = 1.0f;
    up.z = 0.0f;
    int big = 0;
    Fx *fx = new Fx;
    if (!fx)
        return 0;
    fx->flags = 0;
    fx->model = (int)owner;
    fx->mesh = Model_FindMesh((int)owner, D_089BE4D8);
    fx->copyList = Shadow_BuildCopyList((int)owner);
    if (Size_Align16OrFail(0x4000) < Edram_GetFreeSize())
        big = 1;
    if (big == 1 && (fx->texture = Edram_New(0x4000, D_089BE4E4, 0xB2)) != 0)
        fx->flags |= 2;
    else
        fx->texture = Mem_NewArray(0x4000);
    fx->camera.left = 0;
    fx->camera.top = 0;
    Camera_SetWidth(&fx->camera, 0x80);
    Camera_SetHeight(&fx->camera, 0x40);
    Camera_SetUp(&fx->camera, &up);
    return fx;
}
}
