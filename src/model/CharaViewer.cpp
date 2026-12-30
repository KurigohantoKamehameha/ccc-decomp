#include "game/chara_viewer.h"
#include "game/actor_funcs.h"
#include "game/chara_viewer_funcs.h"
#include "game/chara_viewer_globals.h"
#include "game/dispatch.h"
#include "game/mem_funcs.h"
#include "game/menu_input_funcs.h"
#include "game/psp_funcs.h"
#include "game/save.h"
#include "game/task_funcs.h"
#include "game/task_globals.h"
#include "game/vec.h"
#include "game/vfpu_funcs.h"
#include "game/gu.h"

CharaViewer *CharaViewer_Ctor(CharaViewer *charaViewer)
{
    Task_Ctor((Task *)charaViewer, 0);
    charaViewer->vtable = CharaViewer_vtable;
    charaViewer->scaleX = 1.5f;
    charaViewer->scaleY = 1.5f;
    charaViewer->scaleZ = 1.5f;
    charaViewer->scaleW = 1.0f;
    charaViewer->x = 350.0f;
    charaViewer->y = 10.0f;
    charaViewer->z = 0.0f;
    charaViewer->w = 1.0f;
    charaViewer->angle = 0.0f;
    charaViewer->active = 0;
    Task_AddChild((Task *)g_RootTask, (Task *)charaViewer);
    Task_SetPriority((Task *)charaViewer, 5);
    return charaViewer;
}

void CharaViewer_Dtor(CharaViewer *charaViewer, int flags)
{
    if (charaViewer) {
        charaViewer->vtable = CharaViewer_vtable;
        Task_Dtor((Task *)charaViewer, 0);
        if (flags & 1)
            Mem_Free(charaViewer);
    }
}

void CharaViewer_SetActive(CharaViewer *charaViewer, unsigned char active)
{
    charaViewer->active = active;
}

struct ViewerActor {
    char pad[0x1C04];
    VTABLE
    VIRTUAL(1, void, Refresh, (), (void *), (self));
};

void CharaViewer_Update(CharaViewer *charaViewer)
{
    if (charaViewer->active) {
        int id = g_Save.playerId;
        if (id != -1) {
            Actor *actor = Actor_FindById(id);
            if (actor) {
                if (MenuInput_IsLHeld())
                    charaViewer->angle += 0.2f;
                else if (MenuInput_IsRHeld())
                    charaViewer->angle -= 0.2f;
                ((ViewerActor *)actor)->Refresh();
                Actor_SetShapeEnabled(actor, 0);
            }
        }
    }
}

struct DrawViewerActor {
    char pad00[0x430];
    Mat44A matrix;
    char pad470[0x1794];
    VTABLE
    VIRTUAL(1, void, v0, (), (void *), (self));
    VIRTUAL(2, void, v1, (), (void *), (self));
};

void CharaViewer_Draw(CharaViewer *charaViewer)
{
    if (!charaViewer->active) {
        return;
    }
    int id = g_Save.playerId;
    if (id == -1) {
        return;
    }
    Actor *actor = Actor_FindById(id);
    if (!actor) {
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
    sceGuSetMatrix(GU_MATRIX_PROJECTION, &proj);
    Vfpu_Mat4Identity(&view);
    Vfpu_Mat4LookAt(&view, &eye, &at, &up);
    sceGuSetMatrix(GU_MATRIX_VIEW, &view);
    Vfpu_Mat4Identity(&world);
    Vfpu_Mat4Identity(&scale);
    scale.m[0][0] = charaViewer->scaleX;
    scale.m[1][1] = charaViewer->scaleY;
    scale.m[2][2] = charaViewer->scaleZ;
    Vfpu_Mat4Mul(&world, &world, &scale);
    sceVfpuMatrix4RotY(&world, &world, charaViewer->angle);
    Vfpu_Mat4Translate(&world, &world, ((Vec3WA *)&charaViewer->x));
    ((DrawViewerActor *)actor)->matrix = world;
    ((DrawViewerActor *)actor)->v1();
}
