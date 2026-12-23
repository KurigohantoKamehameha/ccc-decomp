#include "game/vec.h"
#include "game/game_camera.h"
typedef struct O { char p[0x1E0]; Vec4 tbl[6]; } O;

typedef struct D { Vec4 v; float f10; char p[0xC]; } D;
extern GameCamera *g_Camera;
extern D D_08ADFAD0[5];
void Camera_UpdateFrustum(O *);
int ModelClip_UpdatePlanes(void)
{
    O *o = ((O *)&g_Camera->camera);
    Camera_UpdateFrustum(o);
    {
        int idx[5] = { 0, 2, 3, 4, 5 };
        int i;
        for (i = 0; i < 5; i++) {
            D_08ADFAD0[i].v.x = o->tbl[idx[i]].x;
            D_08ADFAD0[i].v.y = o->tbl[idx[i]].y;
            D_08ADFAD0[i].v.z = o->tbl[idx[i]].z;
            D_08ADFAD0[i].v.w = o->tbl[idx[i]].w;
            D_08ADFAD0[i].f10 = 0.0f;
        }
    }
    return 0;
}
