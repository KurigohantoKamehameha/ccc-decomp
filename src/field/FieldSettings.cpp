#include "game/field_screen_globals.h"
#include "game/field_settings_funcs.h"
#include "game/field_wave.h"
#include "game/mem_funcs.h"

void *FieldSettings_Ctor(void *selfArg)
{
    FieldSettings *self = (FieldSettings *)selfArg;
    int none = -1;
    self->wave.on = 0;
    self->wave.amplitude = 0.0f;
    self->wave.speed = 0.0f;
    self->wave.phase = 0;
    self->wave.step = 0;
    self->wave.color = none;
    self->wave.flash = 0;
    self->wave.fade = 0.0f;
    self->wave.steps = 0.0f;
    self->fog.on = 0;
    self->fog.color = -1;
    self->fog.near = 0.0f;
    self->fog.far = 0.0f;
    self->fog.f10 = 0;
    self->bloomOn = 0;
    self->bloomBrightness = 0;
    self->bloomSmoothing = 0;
    self->bloomAlpha = 0;
    return self;
}

void FieldSettings_Dtor(void *settings, int flags)
{
    if (settings && (flags & 1))
        Mem_Free(settings);
}

void FieldSettings_InitStatic(void)
{
    FieldSettings_Ctor(&g_SavedFieldState);
}
