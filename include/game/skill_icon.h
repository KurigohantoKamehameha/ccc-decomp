#ifndef GAME_SKILL_ICON_H
#define GAME_SKILL_ICON_H

#include "game/ref.h"
#include "game/layout.h"
#include "game/state_prop.h"

enum SkillIconFlag {
    SKILL_ICON_WITH_NAME_PLATE = 1,
    SKILL_ICON_WITH_FRAME = 2,
    SKILL_ICON_WITH_DIALOG = 4,
    SKILL_ICON_REQUESTED = 7,
    SKILL_ICON_SCRIPT_SHOWS = 8,
    SKILL_ICON_SCRIPT_HIDES = 0x10,
    SKILL_ICON_FIELD_SHOWS = 0x20,
    SKILL_ICON_FIELD_HIDES = 0x40
};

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
    REF(void) vtable;
    char pad48[0x8];
    Layout layout;
    ScreenState state;
    SkillIconParams params;
    int flags;
    char padCC[0x4];
} SkillIcon;

#endif
