#include "game/stl.h"
#include "game/vec.h"
#include "game/camera_funcs.h"
#include "game/edram_funcs.h"
#include "game/mem_funcs.h"
#include "game/model_funcs.h"
#include "game/shadow_funcs.h"
#include "game/size_funcs.h"

extern "C" {
struct CameraHead {
    int dirty;
    int left;
    int top;
};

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

    Fx() { Camera_Ctor((Camera *)&camera); }
};

extern "C" {
extern char D_089BE4D8[];
extern char D_089BE4E4[];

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
    fx->mesh = (int)Model_FindMesh((int)owner, D_089BE4D8);
    fx->copyList = (int)Shadow_BuildCopyList((int)owner);
    if (Size_Align16OrFail(0x4000) < Edram_GetFreeSize())
        big = 1;
    if (big == 1 && (fx->texture = Edram_New(0x4000, D_089BE4E4, 0xB2)) != 0)
        fx->flags |= 2;
    else
        fx->texture = Mem_NewArray(0x4000);
    fx->camera.left = 0;
    fx->camera.top = 0;
    Camera_SetWidth((Camera *)&fx->camera, 0x80);
    Camera_SetHeight((Camera *)&fx->camera, 0x40);
    Camera_SetUp((Camera *)&fx->camera, (const Vec3W *)&up);
    return fx;
}
}
