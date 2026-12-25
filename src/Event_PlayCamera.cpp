#include "game/event_res_funcs.h"
#include "game/vec.h"
#include "game/event.h"
#include "game/game_camera.h"
#include "game/game_camera_funcs.h"
#include "game/event_funcs.h"
#include "game/cam_bank_funcs.h"
#include "game/camera_globals.h"

struct Vec3WView : Vec3W {
    Vec3WView(float a, float b, float c)
    {
        x = a;
        y = b;
        z = c;
    }
};


void Event_PlayCamera(Event *o, int idx)
{
    if (EventRes_GetCount(o->res, 6) < idx)
        return;
    void *u = (void *)EventRes_GetCamBank(o->res, idx)->handle;
    if (!u)
        return;
    int target = (int)CamBank_Find((CamBank *)u, 0);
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
