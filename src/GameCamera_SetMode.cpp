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
extern "C" void GameCamera_SetMode(GameCamera *s, int mode, bool force)
{
    s->smoothFrame = 0;
    if (mode == s->mode && !force)
        return;
    s->prevMode = s->mode;
    s->mode = mode;
    s->f3D8 = 0;
    s->flags |= 0x100;
    s->flags &= ~0x200;
    if (!s->shakeForever)
        GameCamera_HaltShake(s);
    else
    {
        Vec3WA t;
        Vec3WA *pt = &t;
        t.x = s->eye.x;
        t.y = s->eye.y;
        t.z = s->eye.z;
        s->shakeEye = t;
        pt->x = s->target.x;
        pt->y = s->target.y;
        t.z = s->target.z;
        s->shakeTarget = t;
    }
    s->camAnim = 0;
    s->flags |= 0x20;
    switch (s->mode)
    {
    case 0:
        break;
    case 13:
        s->pathId = 0;
    case 1:
        {
            Actor *a = Actor_FindByKind(s->actorKind);
            if (a)
                s->angles.y = Actor_GetYaw(a) + 3.1415927f;
            s->flags = 2;
            break;
        }
    case 15:
        s->flags = 2;
        break;
    case 6:
    case 9:
        s->pathId = 0;
        break;
    case 2:
        if (s->prevMode != 7)
        {
            GameCamera_SetBattleMode(s, 0);
        }
        s->f440 = -1;
        s->f3F0 = 0;
        break;
    case 7:
    case 11:
    case 14:
        s->shotFrame = 0;
        if (s->mode == 11)
        {
            int r = -1;
            Battle *b = Battle_Get();
            if (b)
                r = Battle_TakeNextShot(b);
            if (r != -1)
                s->lastRandomShot = r;
            else
            {
                Rng g;
                int v;
                do
                {
                    v = g.next() % 3;
                    if (v != s->lastRandomShot)
                    {
                        s->lastRandomShot = v;
                        break;
                    }
                }
                while (1);
            }
        }
        break;
    }
}
