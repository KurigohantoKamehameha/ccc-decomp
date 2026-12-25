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
    ScreenFilter *screenFilter = (ScreenFilter *)ScreenFilter_Get();
    FieldWave *fieldWave = (FieldWave *)BgField_GetWave();
    C *fog = (C *)BgField_GetFog();
    if (!restore) {
        g_SavedFieldState.waveOn = fieldWave->on;
        g_SavedFieldState.waveAmplitude = fieldWave->amplitude;
        g_SavedFieldState.waveSpeed = fieldWave->speed;
        g_SavedFieldState.wavePhase = fieldWave->phase;
        g_SavedFieldState.waveStep = fieldWave->step;
        g_SavedFieldState.waveColor = fieldWave->color;
        g_SavedFieldState.waveFade = fieldWave->fade;
        g_SavedFieldState.waveSteps = fieldWave->steps;
        g_SavedFieldState.fogOn = fog->on;
        g_SavedFieldState.fogColor = fog->color;
        g_SavedFieldState.fogNear = fog->near;
        g_SavedFieldState.fogFar = fog->far;
        g_SavedFieldState.f34 = fog->f10;
        g_SavedFieldState.bloomOn = g_GameState.screenParams[0];
        g_SavedFieldState.bloomBrightness = g_GameState.screenParams[1];
        g_SavedFieldState.bloomSmoothing = g_GameState.screenParams[2];
        g_SavedFieldState.bloomAlpha = g_GameState.screenParams[3];
        g_SavedScreenFilter.on = screenFilter->on;
        g_SavedScreenFilter.blend = screenFilter->blend;
        memcpy(g_SavedScreenFilter.colors, screenFilter->colors, sizeof(screenFilter->colors));
    } else {
        screenFilter->on = g_SavedScreenFilter.on;
        screenFilter->blend = g_SavedScreenFilter.blend;
        fieldWave->on = g_SavedFieldState.waveOn;
        fieldWave->amplitude = g_SavedFieldState.waveAmplitude;
        fieldWave->speed = g_SavedFieldState.waveSpeed;
        fieldWave->phase = g_SavedFieldState.wavePhase;
        fieldWave->step = g_SavedFieldState.waveStep;
        fieldWave->color = g_SavedFieldState.waveColor;
        fieldWave->fade = g_SavedFieldState.waveFade;
        fieldWave->steps = g_SavedFieldState.waveSteps;
        fog->on = g_SavedFieldState.fogOn;
        fog->color = g_SavedFieldState.fogColor;
        fog->near = g_SavedFieldState.fogNear;
        fog->far = g_SavedFieldState.fogFar;
        fog->f10 = g_SavedFieldState.f34;
        g_GameState.screenParams[0] = g_SavedFieldState.bloomOn;
        g_GameState.screenParams[1] = g_SavedFieldState.bloomBrightness;
        g_GameState.screenParams[2] = g_SavedFieldState.bloomSmoothing;
        g_GameState.screenParams[3] = g_SavedFieldState.bloomAlpha;
    }
}
}
