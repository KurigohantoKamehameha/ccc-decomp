#include "game/actor_funcs.h"

extern "C" {
void sceGuFog(float, float, unsigned int);
void sceGuEnable(int);
void Model_SetFog(Model *, float, float, unsigned int);
void Model_SetFlags(Model *, int);
}

void Actor_ApplyOverlay(Actor *actor)
{
    float near = 0.0f, far = 1000.0f;
    if (actor->overlayState <= 0)
        return;
    int a = 255, b = a, g = a, r = a;
    float len = actor->overlayLength, time = actor->overlayTime;
    int from = actor->overlayFrom, to = actor->overlayTo;
    float t = 255.0f / len * time;
    switch (actor->overlayMode) {
    case 0: {
        near = 255.0f;
        far = near - 255.0f;
        r = (int)((unsigned)(from >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(from >> 0 & 0xFF)) / len * time);
        g = (int)((unsigned)(from >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(from >> 8 & 0xFF)) / len * time);
        b = (int)((unsigned)(from >> 16 & 0xFF) +
                  (int)((to >> 16 & 0xFF) - (unsigned)(from >> 16 & 0xFF)) / len * time);
        a = (int)((unsigned)(from >> 24 & 0xFF) +
                  (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    }
    case 1:
        near = 255.0f - t;
        far = near - 255.0f;
        r = from & 0xFF;
        g = from >> 8 & 0xFF;
        b = from >> 16 & 0xFF;
        a = (int)((unsigned)(from >> 24 & 0xFF) +
                  (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    case 2:
        b = 255;
        g = 255;
        r = 255;
        a = (int)((unsigned)(from >> 24 & 0xFF) +
                  (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    case 3: {
        float lum = (float)((to & 0xFF) + (to >> 8 & 0xFF) + (to >> 16 & 0xFF)) / 3.0f / 255.0f * 255.0f;
        near = -((255.0f - lum) / len * time);
        far = near + 255.0f;
        from = (to >> 24 & 0xFF) < 255 ? -1 : 0xFFFFFF;
        r = (int)((unsigned)(from >> 0 & 0xFF) + (int)((to >> 0 & 0xFF) - (unsigned)(from >> 0 & 0xFF)) / len * time);
        g = (int)((unsigned)(from >> 8 & 0xFF) + (int)((to >> 8 & 0xFF) - (unsigned)(from >> 8 & 0xFF)) / len * time);
        b = (int)((unsigned)(from >> 16 & 0xFF) +
                  (int)((to >> 16 & 0xFF) - (unsigned)(from >> 16 & 0xFF)) / len * time);
        a = (int)((unsigned)(from >> 24 & 0xFF) +
                  (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    }
    case 4:
        near = -t;
        far = near + 255.0f;
        r = to & 0xFF;
        g = to >> 8 & 0xFF;
        b = to >> 16 & 0xFF;
        a = (int)((unsigned)(from >> 24 & 0xFF) +
                  (int)((to >> 24 & 0xFF) - (unsigned)(from >> 24 & 0xFF)) / len * time);
        break;
    }
    int color = (b << 16) | (g << 8) | r;
    sceGuFog(near, far, color);
    sceGuEnable(7);
    actor->model.flags |= 0x40;
    actor->model.alpha = (int)((float)a / 255.0f * 255.0f);
    Model_SetFog(&actor->model, near, far, color);
    Model_SetFlags(&actor->model, 0x10000);
}
