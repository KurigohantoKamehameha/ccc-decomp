#ifndef GAME_EFFECT_SYSTEM_GLOBALS_H
#define GAME_EFFECT_SYSTEM_GLOBALS_H

enum EffectSystemFlag {
    EFFECT_SYSTEM_READY = 1,
    EFFECT_SYSTEM_RENDERING = 2,
    EFFECT_SYSTEM_FIELD_OPEN = 4,
    EFFECT_SYSTEM_BATTLE_OPEN = 8,
    EFFECT_SYSTEM_PAUSED = 0x40
};

#ifdef __cplusplus
extern "C" {
#endif
extern int g_EffectSystem;
#ifdef __cplusplus
}
#endif

#endif
