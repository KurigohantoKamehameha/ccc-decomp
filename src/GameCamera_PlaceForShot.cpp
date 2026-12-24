#include "game/vec.h"
#include "game/battle.h"
#include "game/game_camera.h"
struct Cfg { int f0, idx, f8; float fC, f10, f14, f18, f1C, f20, f24; int rest[11]; };
struct Turn { char p[0x14]; int kind; };


extern "C" {
void GameCamera_AddShotOffset(GameCamera *, int, Vec3W *, float, float, float);
void GameCamera_PlaceAround(GameCamera *, int, Vec3W *, Vec3W *, float, float, float, float);
}
inline float MaxR(const float &v, const float &lo) { return v < lo ? lo : v; }
inline float Mirror(int k, float v) { float r = v; if (k == 1 || k == 3) r = -v; return r; }
inline float Flip(int k, float v) { if (k == 1 || k == 3) return -v; return v; }
extern "C" bool GameCamera_PlaceForShot(GameCamera *s, int a, Vec3W *v, Cfg c)
{
    Battle *b = Battle_Get();
    if (b == 0)
        return false;
    GameCamera_AddShotOffset(s, c.idx, v, 0.0f, 0.0f, 0.0f);
    v->y = MaxR(v->y, 0.0f);
    int kind = ((Turn *)b->shotUnit)->kind;
    float z = c.f14, x = c.fC, y = Mirror(kind, c.f10), w = c.f18;
    GameCamera_PlaceAround(s, a, v, &s->shotForward, z, x, y, w);
    if (c.f1C != 0.0f || c.f20 != 0.0f || c.f24 != 0.0f)
        GameCamera_AddShotOffset(s, c.idx, v, Flip(kind, c.f1C), c.f20, c.f24);
    return true;
}
