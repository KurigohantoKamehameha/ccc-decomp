#include "game/vec.h"

struct Obj { char p0[0x330]; Vec3A b, a; char p350[0x190]; Vec3A a0, b0; int cnt, total; float ax, ay; int mode; char p514[0x10]; unsigned char loop; };
extern "C" { float func_08988F74(float); float func_08988E4C(float); int rand(void); int Event_Get(void); extern int g_CameraShakeFrame; extern float g_CameraShakePhaseX, g_CameraShakePhaseY; }
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline float Lerp(float a, float b, float t) { return a + (b - a) * t; }
inline float Max(float a, float b) { if (!(a < b)) b = a; return b; }
extern "C" void GameCamera_UpdateShake(Obj *o)
{
    if (!o->loop) {
        if (o->total < o->cnt || o->cnt == -1)
            return;
    }
    Vec3A a;
    Vec3A *pa = &a;
    Vec3A b;
    Vec3A *pb = &b;
    a.x = o->a0.x;
    a.y = o->a0.y;
    a.z = o->a0.z;
    b.x = o->b0.x;
    b.y = o->b0.y;
    b.z = o->b0.z;
    float zero = 0.0f;
    float ax = 0, ay = 0;
    Vec3A d;
    Vec3A *pd = &d;
    int n;
    int *pn = &n;
    int alt = 1;
    switch (o->mode) {
    case 1:
        float t = (float)o->cnt / (float)o->total;
        ax = Lerp(o->ax, zero, t);
        ay = Lerp(o->ay, zero, t);
        break;
    case 2:
        {
            float t = (float)o->cnt / (float)o->total;
            ax = Lerp(zero, o->ax, t);
            ay = Lerp(zero, o->ay, t);
            break;
        }
    case 3:
        alt = 0;
        ax = o->ax * func_08988F74(g_CameraShakePhaseX * 0.017453292f);
        ay = o->ay * func_08988F74(g_CameraShakePhaseY * 0.017453292f);
        g_CameraShakePhaseX += 90.0f;
        g_CameraShakePhaseY += 90.0f;
        if (g_CameraShakeFrame < 5) {
            o->ax *= 0.8f;
            o->ay *= 0.8f;
        } else if (g_CameraShakeFrame < 9) {
            o->ax *= 0.75f;
            o->ay *= 0.75f;
        } else {
            o->ax *= 0.6f;
            o->ay *= 0.6f;
        }
        o->ax = Max(o->ax, zero);
        o->ay = Max(o->ay, zero);
        if (++g_CameraShakeFrame >= 30 && o->loop)
            g_CameraShakeFrame = 30;
        a.x += ax;
        b.x += ax;
        a.y += ay;
        b.y += ay;
        break;
    case 0:
    case 4:
        int ev = Event_Get();
        alt = 0;
        a = o->a;
        b = o->b;
        Rng r;
        g_CameraShakePhaseX = r.next() % 360;
        g_CameraShakePhaseY = r.next() % 360;
        ax = o->ax * func_08988E4C(g_CameraShakePhaseX * 0.017453292f);
        ay = o->ay * func_08988F74(g_CameraShakePhaseY * 0.017453292f);
        if (++g_CameraShakeFrame >= 30 && o->loop)
            g_CameraShakeFrame = 30;
        if (ev) {
            a.x = o->a0.x + ax;
            b.x = o->b0.x + ax;
            a.y = o->a0.y + ay;
            b.y = o->b0.y + ay;
        } else {
            a.x += ax;
            b.x += ax;
            a.y += ay;
            b.y += ay;
        }
        break;
    default:
        ax = o->ax;
        ay = o->ay;
        break;
    }
    if (alt) {
        if (o->cnt % 2 == 0) {
            a.x += ax;
            a.y -= ay;
            b.x += ax;
            b.y -= ay;
        } else {
            a.x -= ax;
            a.y += ay;
            b.x -= ax;
            b.y += ay;
        }
    }
    if (!o->loop) {
        if (++o->cnt == o->total) {
            if (o->mode != 4) {
                a = o->a0;
                b = o->b0;
            } else
                o->cnt = -1;
        }
    }
    o->a = a;
    o->b = b;
}
