#ifndef GAME_FIELD_DIALOG_GLOBALS_H
#define GAME_FIELD_DIALOG_GLOBALS_H

#include "game/ref.h"

typedef struct FieldDialog FieldDialog;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(FieldDialog) g_FieldDialog;
extern char FieldDialog_vtable[];
#ifdef __cplusplus
}
#endif

#endif
