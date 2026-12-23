#include "game/vec.h"

struct Context {char pad[0x50]; char camera[1];};
extern "C" Context *D_08A27468;
extern "C" void func_08842908(int,Vec3W *,int,Vec3W *);
extern "C" void Camera_Project(void *,Vec3W *,Vec3W *);
extern "C" void func_08857884(int unused,int id,int kind,int x,int y,Vec3W *out)
{
    Vec3W scratch, pos, center;
    func_08842908(id,&pos,kind,&scratch);
    Camera_Project(D_08A27468->camera,&pos,&pos);
    pos.x += (float)x;
    pos.y += (float)y;
    center.x=240.0f;
    center.y=136.0f;
    center.z=0.0f;
    pos.x-=center.x;
    pos.y-=center.y;
    *out=pos;
}
