#ifndef GAME_SKILL_ICON_GLOBALS_H
#define GAME_SKILL_ICON_GLOBALS_H

#include "game/asset_buffer.h"

typedef struct SkillIcon SkillIcon;

#ifdef __cplusplus
extern "C" {
#endif
extern SkillIcon *g_SkillIcon;
extern AssetBuffer g_SkillIconText;
extern char SkillIcon_vtable[];
#ifdef __cplusplus
}
#endif

#endif
