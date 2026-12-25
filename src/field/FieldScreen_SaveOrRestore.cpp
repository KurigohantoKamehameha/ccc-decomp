#include "game/save.h"
#include "game/screen_filter.h"
#include "game/field_wave.h"
#include "game/bg_field_funcs.h"
#include "game/field_screen_funcs.h"
#include "game/libc_funcs.h"
#include "game/screen_filter_funcs.h"

extern "C" {
extern FieldSettings g_SavedFieldState;
extern ScreenFilter g_SavedScreenFilter;

void FieldScreen_SaveOrRestore(unsigned char restore)
{
    ScreenFilter *screenFilter = (ScreenFilter *)ScreenFilter_Get();
    FieldWave *fieldWave = (FieldWave *)BgField_GetWave();
    FieldFog *fog = (FieldFog *)BgField_GetFog();
    if (!restore) {
        g_SavedFieldState.wave.on = fieldWave->on;
        g_SavedFieldState.wave.amplitude = fieldWave->amplitude;
        g_SavedFieldState.wave.speed = fieldWave->speed;
        g_SavedFieldState.wave.phase = fieldWave->phase;
        g_SavedFieldState.wave.step = fieldWave->step;
        g_SavedFieldState.wave.color = fieldWave->color;
        g_SavedFieldState.wave.fade = fieldWave->fade;
        g_SavedFieldState.wave.steps = fieldWave->steps;
        g_SavedFieldState.fog.on = fog->on;
        g_SavedFieldState.fog.color = fog->color;
        g_SavedFieldState.fog.near = fog->near;
        g_SavedFieldState.fog.far = fog->far;
        g_SavedFieldState.fog.f10 = fog->f10;
        g_SavedFieldState.bloomOn = g_GameState.screenParams[0];
        g_SavedFieldState.bloomBrightness = g_GameState.screenParams[1];
        g_SavedFieldState.bloomSmoothing = g_GameState.screenParams[2];
        g_SavedFieldState.bloomAlpha = g_GameState.screenParams[3];
        g_SavedScreenFilter.enabled = screenFilter->enabled;
        g_SavedScreenFilter.blend = screenFilter->blend;
        memcpy(g_SavedScreenFilter.colors, screenFilter->colors, sizeof(screenFilter->colors));
    } else {
        screenFilter->enabled = g_SavedScreenFilter.enabled;
        screenFilter->blend = g_SavedScreenFilter.blend;
        fieldWave->on = g_SavedFieldState.wave.on;
        fieldWave->amplitude = g_SavedFieldState.wave.amplitude;
        fieldWave->speed = g_SavedFieldState.wave.speed;
        fieldWave->phase = g_SavedFieldState.wave.phase;
        fieldWave->step = g_SavedFieldState.wave.step;
        fieldWave->color = g_SavedFieldState.wave.color;
        fieldWave->fade = g_SavedFieldState.wave.fade;
        fieldWave->steps = g_SavedFieldState.wave.steps;
        fog->on = g_SavedFieldState.fog.on;
        fog->color = g_SavedFieldState.fog.color;
        fog->near = g_SavedFieldState.fog.near;
        fog->far = g_SavedFieldState.fog.far;
        fog->f10 = g_SavedFieldState.fog.f10;
        g_GameState.screenParams[0] = g_SavedFieldState.bloomOn;
        g_GameState.screenParams[1] = g_SavedFieldState.bloomBrightness;
        g_GameState.screenParams[2] = g_SavedFieldState.bloomSmoothing;
        g_GameState.screenParams[3] = g_SavedFieldState.bloomAlpha;
    }
}
}
