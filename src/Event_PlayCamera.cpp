#include "game/vec.h"
#include "game/event.h"
#include "game/game_camera.h"

struct Vec3WView : Vec3W {
    Vec3WView(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};

extern "C" GameCamera *g_Camera;
extern "C" int CamBank_Find(void *, int);
extern "C" void GameCamera_SetMode(GameCamera *, int, void *);
extern "C" int EventRes_GetCount(void *, int);
extern "C" void **EventRes_GetCamBank(void *, int);

extern "C" void Event_PlayCamera(Event *o, int idx)
{
    if (EventRes_GetCount(o->res, 6) < idx)
        return;
    void *u = *EventRes_GetCamBank(o->res, idx);
    if (!u)
        return;
    int target = CamBank_Find(u, 0);
    if (target) {
        float zero = 0;
        Vec3WView pos(zero, zero, zero);
        GameCamera *c = g_Camera;
        int flag = 0;
        GameCamera_SetMode(c, 12, 0);
        c->camAnim = target;
        c->camAnimTime = zero;
        c->camAnimPaused = 0;
        c->camAnimLoop = flag;
        c->moveTarget = pos;
        c->moveYaw = zero;
        c->moveScale = 1.0f;
        c->flags = c->flags | 0x20;
    }
}
