#ifndef GAME_COMMAND_FUNCS_H
#define GAME_COMMAND_FUNCS_H

#include "game/addr.h"

typedef struct EquipParam EquipParam;

#ifdef __cplusplus
extern "C" {
#endif
UAddr Command_FormatBoostMp(EquipParam *equip);
#ifdef __cplusplus
}
#endif

#endif
