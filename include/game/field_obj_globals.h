#ifndef GAME_FIELD_OBJ_GLOBALS_H
#define GAME_FIELD_OBJ_GLOBALS_H

#include "game/script_state.h"

typedef struct FieldObjList FieldObjList;

#ifdef __cplusplus
extern "C" {
#endif
extern FieldObjList *g_FieldObjLists[4];
extern int g_FieldObjPool;
extern Script g_FieldObjScripts[0x20];
extern char D_089BDA78[];
extern const char D_089BDA84[];
extern char D_089BDA90[];
extern char D_089BDAC4[];
extern char D_089BDAD0[];
extern char Script_Dtor[];
#ifdef __cplusplus
}
#endif

#endif
