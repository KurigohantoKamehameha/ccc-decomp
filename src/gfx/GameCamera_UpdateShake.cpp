#include "game/vec.h"
#include "game/game_camera.h"
#include "game/rng.h"
#include "game/event_funcs.h"
#include "game/game_camera_funcs.h"
#include "game/libc_funcs.h"
#include "game/camera_globals.h"

inline float Lerp(float a, float b, float t)
{
    return a + (b - a) * t;
}

inline float Max(float a, float b)
{
    if (!(a < b))
        b = a;
    return b;
}

void GameCamera_UpdateShake(GameCamera *camera)
{
    if (!camera->shakeForever) {
        if (camera->shakeFrames < camera->shakeFrame || camera->shakeFrame == -1)
            return;
    }
    Vec3A eye;
    Vec3A *pa = &eye;
    Vec3A target;
    Vec3A *pb = &target;
    eye.x = camera->shakeEye.x;
    eye.y = camera->shakeEye.y;
    eye.z = camera->shakeEye.z;
    target.x = camera->shakeTarget.x;
    target.y = camera->shakeTarget.y;
    target.z = camera->shakeTarget.z;
    float zero = 0.0f;
    float shakeX = 0, shakeY = 0;
    Vec3A d;
    Vec3A *pd = &d;
    int n;
    int *pn = &n;
    int alt = 1;
    switch (camera->shakeMode) {
    case 1:
        float t = (float)camera->shakeFrame / (float)camera->shakeFrames;
        shakeX = Lerp(camera->shakeX, zero, t);
        shakeY = Lerp(camera->shakeY, zero, t);
        break;
    case 2: {
        float t = (float)camera->shakeFrame / (float)camera->shakeFrames;
        shakeX = Lerp(zero, camera->shakeX, t);
        shakeY = Lerp(zero, camera->shakeY, t);
        break;
    }
    case 3:
        alt = 0;
        shakeX = camera->shakeX * sinf(g_CameraShakePhaseX * 0.017453292f);
        shakeY = camera->shakeY * sinf(g_CameraShakePhaseY * 0.017453292f);
        g_CameraShakePhaseX += 90.0f;
        g_CameraShakePhaseY += 90.0f;
        if (g_CameraShakeFrame < 5) {
            camera->shakeX *= 0.8f;
            camera->shakeY *= 0.8f;
        } else if (g_CameraShakeFrame < 9) {
            camera->shakeX *= 0.75f;
            camera->shakeY *= 0.75f;
        } else {
            camera->shakeX *= 0.6f;
            camera->shakeY *= 0.6f;
        }
        camera->shakeX = Max(camera->shakeX, zero);
        camera->shakeY = Max(camera->shakeY, zero);
        if (++g_CameraShakeFrame >= 30 && camera->shakeForever)
            g_CameraShakeFrame = 30;
        eye.x += shakeX;
        target.x += shakeX;
        eye.y += shakeY;
        target.y += shakeY;
        break;
    case 0:
    case 4:
        int event = Event_Get();
        alt = 0;
        eye = (*(Vec3A *)&camera->eye);
        target = (*(Vec3A *)&camera->target);
        Rng rng;
        g_CameraShakePhaseX = rng.Next() % 360;
        g_CameraShakePhaseY = rng.Next() % 360;
        shakeX = camera->shakeX * cosf(g_CameraShakePhaseX * 0.017453292f);
        shakeY = camera->shakeY * sinf(g_CameraShakePhaseY * 0.017453292f);
        if (++g_CameraShakeFrame >= 30 && camera->shakeForever)
            g_CameraShakeFrame = 30;
        if (event) {
            eye.x = camera->shakeEye.x + shakeX;
            target.x = camera->shakeTarget.x + shakeX;
            eye.y = camera->shakeEye.y + shakeY;
            target.y = camera->shakeTarget.y + shakeY;
        } else {
            eye.x += shakeX;
            target.x += shakeX;
            eye.y += shakeY;
            target.y += shakeY;
        }
        break;
    default:
        shakeX = camera->shakeX;
        shakeY = camera->shakeY;
        break;
    }
    if (alt) {
        if (camera->shakeFrame % 2 == 0) {
            eye.x += shakeX;
            eye.y -= shakeY;
            target.x += shakeX;
            target.y -= shakeY;
        } else {
            eye.x -= shakeX;
            eye.y += shakeY;
            target.x -= shakeX;
            target.y += shakeY;
        }
    }
    if (!camera->shakeForever) {
        if (++camera->shakeFrame == camera->shakeFrames) {
            if (camera->shakeMode != 4) {
                eye = (*(Vec3A *)&camera->shakeEye);
                target = (*(Vec3A *)&camera->shakeTarget);
            } else
                camera->shakeFrame = -1;
        }
    }
    (*(Vec3A *)&camera->eye) = eye;
    (*(Vec3A *)&camera->target) = target;
}
