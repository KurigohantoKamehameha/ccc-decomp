#include "game/vec.h"

struct CamA { float dist, height, y; char p[0x1C]; float a, b, c, roll, tilt; };
struct CamB { float dist, height, y, a, b, c, roll, tilt; char p[0x30]; };
struct CamSet { CamA a; char p[0x6A8]; CamB b, c; };
struct Battle { char p[0x360]; CamSet *cams; };
struct Cam { char p[0x3E4]; float fov; };
extern "C" {
Battle *Battle_Get(void);
void func_0884D960(Battle *, Vec3WA *, Vec3WA *);
float Vfpu_Sqrtf(float);
int func_0884D778(Battle *, float);
void func_0882D65C(Cam *, Vec3WA *, Vec3WA *, Vec3WA *, float, float, float, float);
void func_0882C544(Cam *, float);
void func_0882E114(Cam *, float);
}
inline float Len(const Vec3WA &v) { return Vfpu_Sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }
extern "C" void func_08831E98(Cam *s, Vec3WA *at, Vec3WA *eye, int mode)
{
    at->x = at->y = at->z = 0;
    eye->x = eye->y = eye->z = 0;
    Battle*b = Battle_Get();
    Vec3WA dir;
    if (b)
    {
        func_0884D960(b, &dir, eye);
        float len = Len(dir);
float dist = 0, angle = 0, lo = 0, hi = 0, da = 0, db = 0, dc = 0, y = 0, tilt = 0; float roll;
        CamSet *st = b->cams; CamA *a = &st->a; CamB *b1 = &st->b, *b2 = &st->c;
        roll = 0; switch (mode)
        {
        case 0: lo = a->dist; hi = a->height; da = a->a; db = a->b; dc = a->c; y = a->y; tilt = a->tilt; roll = a->roll; s->fov = 90.0f; break;
        case 1: lo = b1->dist; hi = b1->height; da = b1->a; db = b1->b; dc = b1->c; y = b1->y; tilt = b1->tilt; roll = b1->roll; s->fov = 90.0f; break;
        case 2: lo = b2->dist; hi = b2->height; da = b2->a; db = b2->b; dc = b2->c; y = b2->y; tilt = b2->tilt; roll = b2->roll; s->fov = 90.0f; break;
        }
        switch (func_0884D778(b, len))
        {
        case 0:
            dist = lo;
            angle = da;
            break;
        case 1:
            dist = 0.25f * (len - 2.0f) * (hi - lo) + lo;
            angle = db;
            break;
        case 2:
            dist = hi;
            angle = dc;
            break;
        }
        eye->y = y;
        func_0882D65C(s, at, eye, &dir, dist, angle, s->fov, tilt);
        func_0882C544(s, 0.017453292f * tilt);
        func_0882E114(s, roll);
    }
}
