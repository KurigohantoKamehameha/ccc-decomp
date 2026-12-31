#ifndef GAME_STAFF_ROLL_GLOBALS_H
#define GAME_STAFF_ROLL_GLOBALS_H

#include "game/ref.h"

typedef struct StaffRoll StaffRoll;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(StaffRoll) g_StaffRoll;
extern int g_StaffRollEffectPack;
extern int g_StaffRollMotionsA[3];
extern int g_StaffRollMotionsB[3];
extern char StaffRoll_vtable[];
#ifdef __cplusplus
}
#endif

#endif
