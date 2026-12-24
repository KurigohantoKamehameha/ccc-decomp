#include "game/save.h"
#include "game/screen_filter.h"
#include "game/field_wave.h"
#include "game/bg_field_funcs.h"
#include "game/field_screen_funcs.h"
#include "game/libc_funcs.h"
#include "game/screen_filter_funcs.h"

extern "C" {
typedef struct C {
    int on;
    int color;
    float near;
    float far;
    int f10;
} C;

typedef struct Bk {
    int waveOn;
    float waveAmplitude;
    float waveSpeed;
    int wavePhase;
    int waveStep;
    int waveColor;
    int waveFlash;
    float waveFade;
    float waveSteps;
    int fogOn;
    int fogColor;
    float fogNear;
    float fogFar;
    int f34;
    int bloomOn;
    int bloomBrightness;
    int bloomSmoothing;
    int bloomAlpha;
} Bk;

extern Bk g_SavedFieldState;
extern ScreenFilter g_SavedScreenFilter;

void FieldScreen_SaveOrRestore(unsigned char restore)
{
    ScreenFilter *a = (ScreenFilter *)ScreenFilter_Get();
    FieldWave *b = (FieldWave *)BgField_GetWave();
    C *c = (C *)BgField_GetFog();
    if (!restore) {
        g_SavedFieldState.waveOn = b->on;
        g_SavedFieldState.waveAmplitude = b->amplitude;
        g_SavedFieldState.waveSpeed = b->speed;
        g_SavedFieldState.wavePhase = b->phase;
        g_SavedFieldState.waveStep = b->step;
        g_SavedFieldState.waveColor = b->color;
        g_SavedFieldState.waveFade = b->fade;
        g_SavedFieldState.waveSteps = b->steps;
        g_SavedFieldState.fogOn = c->on;
        g_SavedFieldState.fogColor = c->color;
        g_SavedFieldState.fogNear = c->near;
        g_SavedFieldState.fogFar = c->far;
        g_SavedFieldState.f34 = c->f10;
        g_SavedFieldState.bloomOn = g_GameState.screenParams[0];
        g_SavedFieldState.bloomBrightness = g_GameState.screenParams[1];
        g_SavedFieldState.bloomSmoothing = g_GameState.screenParams[2];
        g_SavedFieldState.bloomAlpha = g_GameState.screenParams[3];
        g_SavedScreenFilter.on = a->on;
        g_SavedScreenFilter.blend = a->blend;
        memcpy(g_SavedScreenFilter.colors, a->colors, sizeof(a->colors));
    } else {
        a->on = g_SavedScreenFilter.on;
        a->blend = g_SavedScreenFilter.blend;
        b->on = g_SavedFieldState.waveOn;
        b->amplitude = g_SavedFieldState.waveAmplitude;
        b->speed = g_SavedFieldState.waveSpeed;
        b->phase = g_SavedFieldState.wavePhase;
        b->step = g_SavedFieldState.waveStep;
        b->color = g_SavedFieldState.waveColor;
        b->fade = g_SavedFieldState.waveFade;
        b->steps = g_SavedFieldState.waveSteps;
        c->on = g_SavedFieldState.fogOn;
        c->color = g_SavedFieldState.fogColor;
        c->near = g_SavedFieldState.fogNear;
        c->far = g_SavedFieldState.fogFar;
        c->f10 = g_SavedFieldState.f34;
        g_GameState.screenParams[0] = g_SavedFieldState.bloomOn;
        g_GameState.screenParams[1] = g_SavedFieldState.bloomBrightness;
        g_GameState.screenParams[2] = g_SavedFieldState.bloomSmoothing;
        g_GameState.screenParams[3] = g_SavedFieldState.bloomAlpha;
    }
}
}
