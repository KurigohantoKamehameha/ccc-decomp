#ifndef GAME_SKILL_ICON_H
#define GAME_SKILL_ICON_H

#include "game/layout.h"
#include "game/state_prop.h"

typedef struct SkillIconParams {
    int f0;
#ifdef __cplusplus
    SkillIconParams() {}
    SkillIconParams(const SkillIconParams &o) { f0 = o.f0; }
#endif
} SkillIconParams;

typedef struct SkillIcon {
    char pad0[0x34];
    unsigned char done;
    char pad35[0xF];
    void *vtable;
    char pad48[0x8];
    Layout layout;
    ScreenState state;
    SkillIconParams params;
    int flags;
    char padCC[0x4];
} SkillIcon;

#endif
