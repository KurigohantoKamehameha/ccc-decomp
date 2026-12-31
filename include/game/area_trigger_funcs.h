#ifndef GAME_AREA_TRIGGER_FUNCS_H
#define GAME_AREA_TRIGGER_FUNCS_H

#include "game/addr.h"

#ifdef __cplusplus
extern "C" {
#endif
void AreaTrigger_ClearCurrent(void);
void AreaTrigger_Reset(void);
void AreaTrigger_SetZone(Addr zone);
#ifdef __cplusplus
}
#endif

#endif
