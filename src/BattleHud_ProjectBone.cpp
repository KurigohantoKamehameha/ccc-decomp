#include "game/vec.h"

struct Context {char pad[0x50]; char camera[1];};
extern "C" Context *g_Camera;
extern "C" void BattleUnit_GetBonePos(int,Vec3W *,int,Vec3W *);
extern "C" void Camera_Project(void *,Vec3W *,Vec3W *);
extern "C" void BattleHud_ProjectBone(int unused,int id,int kind,int x,int y,Vec3W *out)
{
    Vec3W scratch, pos, center;
    BattleUnit_GetBonePos(id,&pos,kind,&scratch);
    Camera_Project(g_Camera->camera,&pos,&pos);
    pos.x += (float)x;
    pos.y += (float)y;
    center.x=240.0f;
    center.y=136.0f;
    center.z=0.0f;
    pos.x-=center.x;
    pos.y-=center.y;
    *out=pos;
}
