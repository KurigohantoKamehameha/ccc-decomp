#include "game/vec.h"
#include "game/game_camera.h"
struct Actor;
struct Battle;
extern "C" {
int rand(void);
void GameCamera_HaltShake(GameCamera *);
Actor *Actor_FindByKind(int);
float Actor_GetYaw(Actor *);
void GameCamera_SetBattleMode(GameCamera *, int);
Battle *Battle_Get(void);
int Battle_TakeNextShot(Battle *);
}
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
extern "C" void GameCamera_SetMode(GameCamera *camera, int mode, bool force)
{
    camera->smoothFrame = 0;
    if (mode == camera->mode && !force)
        return;
    camera->prevMode = camera->mode;
    camera->mode = mode;
    camera->modeFrames = 0;
    camera->flags |= 0x100;
    camera->flags &= ~0x200;
    if (!camera->shakeForever)
        GameCamera_HaltShake(camera);
    else
    {
        Vec3WA t;
        Vec3WA *pt = &t;
        t.x = camera->eye.x;
        t.y = camera->eye.y;
        t.z = camera->eye.z;
        camera->shakeEye = t;
        pt->x = camera->target.x;
        pt->y = camera->target.y;
        t.z = camera->target.z;
        camera->shakeTarget = t;
    }
    camera->camAnim = 0;
    camera->flags |= 0x20;
    switch (camera->mode)
    {
    case 0:
        break;
    case 13:
        camera->pathId = 0;
    case 1:
        {
            Actor *a = Actor_FindByKind(camera->actorKind);
            if (a)
                camera->angles.y = Actor_GetYaw(a) + 3.1415927f;
            camera->flags = 2;
            break;
        }
    case 15:
        camera->flags = 2;
        break;
    case 6:
    case 9:
        camera->pathId = 0;
        break;
    case 2:
        if (camera->prevMode != 7)
        {
            GameCamera_SetBattleMode(camera, 0);
        }
        camera->shotPriority = -1;
        camera->viewKind = 0;
        break;
    case 7:
    case 11:
    case 14:
        camera->shotFrame = 0;
        if (camera->mode == 11)
        {
            int r = -1;
            Battle *b = Battle_Get();
            if (b)
                r = Battle_TakeNextShot(b);
            if (r != -1)
                camera->lastRandomShot = r;
            else
            {
                Rng g;
                int v;
                do
                {
                    v = g.next() % 3;
                    if (v != camera->lastRandomShot)
                    {
                        camera->lastRandomShot = v;
                        break;
                    }
                }
                while (1);
            }
        }
        break;
    }
}
