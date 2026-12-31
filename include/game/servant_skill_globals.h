#ifndef GAME_SERVANT_SKILL_GLOBALS_H
#define GAME_SERVANT_SKILL_GLOBALS_H

#include "game/ref.h"

typedef struct SkillTable SkillTable;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(SkillTable) g_ServantSkillTables[26];
#ifdef __cplusplus
}
#endif

#endif
