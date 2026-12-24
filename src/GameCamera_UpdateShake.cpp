#include "game/vec.h"
#include "game/game_camera.h"
extern "C" { float func_08988F74(float); float func_08988E4C(float); int rand(void); int Event_Get(void); extern int g_CameraShakeFrame; extern float g_CameraShakePhaseX, g_CameraShakePhaseY; }
struct Rng { unsigned int s; Rng() : s(rand()) {} unsigned short next() { s = s * 0x343FD + 0x269EC3; return (s >> 16) & 0x7FFF; } };
inline float Lerp(float a, float b, float t) { return a + (b - a) * t; }
inline float Max(float a, float b) { if (!(a < b)) b = a; return b; }
extern "C" void GameCamera_UpdateShake(GameCamera *o)
{
    if (!o->f524) {
        if (o->f504 < o->f500 || o->f500 == -1)
            return;
    }
    Vec3A a;
    Vec3A *pa = &a;
    Vec3A b;
    Vec3A *pb = &b;
    a.x = o->f4E0.x;
    a.y = o->f4E0.y;
    a.z = o->f4E0.z;
    b.x = o->f4F0.x;
    b.y = o->f4F0.y;
    b.z = o->f4F0.z;
    float zero = 0.0f;
    float ax = 0, ay = 0;
    Vec3A d;
    Vec3A *pd = &d;
    int n;
    int *pn = &n;
    int alt = 1;
    switch (o->f510) {
    case 1:
        float t = (float)o->f500 / (float)o->f504;
        ax = Lerp(o->f508, zero, t);
        ay = Lerp(o->f50C, zero, t);
        break;
    case 2:
        {
            float t = (float)o->f500 / (float)o->f504;
            ax = Lerp(zero, o->f508, t);
            ay = Lerp(zero, o->f50C, t);
            break;
        }
    case 3:
        alt = 0;
        ax = o->f508 * func_08988F74(g_CameraShakePhaseX * 0.017453292f);
        ay = o->f50C * func_08988F74(g_CameraShakePhaseY * 0.017453292f);
        g_CameraShakePhaseX += 90.0f;
        g_CameraShakePhaseY += 90.0f;
        if (g_CameraShakeFrame < 5) {
            o->f508 *= 0.8f;
            o->f50C *= 0.8f;
        } else if (g_CameraShakeFrame < 9) {
            o->f508 *= 0.75f;
            o->f50C *= 0.75f;
        } else {
            o->f508 *= 0.6f;
            o->f50C *= 0.6f;
        }
        o->f508 = Max(o->f508, zero);
        o->f50C = Max(o->f50C, zero);
        if (++g_CameraShakeFrame >= 30 && o->f524)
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
        a = (*(Vec3A *)&o->eye);
        b = (*(Vec3A *)&o->target);
        Rng r;
        g_CameraShakePhaseX = r.next() % 360;
        g_CameraShakePhaseY = r.next() % 360;
        ax = o->f508 * func_08988E4C(g_CameraShakePhaseX * 0.017453292f);
        ay = o->f50C * func_08988F74(g_CameraShakePhaseY * 0.017453292f);
        if (++g_CameraShakeFrame >= 30 && o->f524)
            g_CameraShakeFrame = 30;
        if (ev) {
            a.x = o->f4E0.x + ax;
            b.x = o->f4F0.x + ax;
            a.y = o->f4E0.y + ay;
            b.y = o->f4F0.y + ay;
        } else {
            a.x += ax;
            b.x += ax;
            a.y += ay;
            b.y += ay;
        }
        break;
    default:
        ax = o->f508;
        ay = o->f50C;
        break;
    }
    if (alt) {
        if (o->f500 % 2 == 0) {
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
    if (!o->f524) {
        if (++o->f500 == o->f504) {
            if (o->f510 != 4) {
                a = (*(Vec3A *)&o->f4E0);
                b = (*(Vec3A *)&o->f4F0);
            } else
                o->f500 = -1;
        }
    }
    (*(Vec3A *)&o->eye) = a;
    (*(Vec3A *)&o->target) = b;
}
