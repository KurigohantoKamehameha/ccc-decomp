#include "game/vec.h"
#include "game/battle.h"
#include "game/game_camera.h"
struct Pos3W;

struct Cfg {
    int f0, idx, f8;
    float fC, f10, f14, f18, f1C, f20, f24;
    int rest[11];
};

struct Turn {
    char p[0x14];
    int kind;
};

extern "C" {
void GameCamera_AddShotOffset(GameCamera *, int, Vec3W *, float, float, float);
void GameCamera_PlaceAround(GameCamera *, int, Vec3W *, Vec3W *, float, float, float, float);
}

inline float MaxR(const float &v, const float &lo)
{
    return v < lo ? lo : v;
}

inline float Mirror(int k, float v)
{
    float r = v;
    if (k == 1 || k == 3)
        r = -v;
    return r;
}

inline float Flip(int k, float v)
{
    if (k == 1 || k == 3)
        return -v;
    return v;
}

extern "C" bool GameCamera_PlaceForShot(GameCamera *camera, Pos3W *a, Vec3W *target, Cfg c)
{
    Battle *b = Battle_Get();
    if (b == 0)
        return false;
    GameCamera_AddShotOffset(camera, c.idx, target, 0.0f, 0.0f, 0.0f);
    target->y = MaxR(target->y, 0.0f);
    int kind = ((Turn *)b->shotUnit)->kind;
    float z = c.f14, x = c.fC, y = Mirror(kind, c.f10), w = c.f18;
    GameCamera_PlaceAround(camera, (int)a, target, &camera->shotForward, z, x, y, w);
    if (c.f1C != 0.0f || c.f20 != 0.0f || c.f24 != 0.0f)
        GameCamera_AddShotOffset(camera, c.idx, target, Flip(kind, c.f1C), c.f20, c.f24);
    return true;
}
