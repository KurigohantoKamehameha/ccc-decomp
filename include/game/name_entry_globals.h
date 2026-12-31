#ifndef GAME_NAME_ENTRY_GLOBALS_H
#define GAME_NAME_ENTRY_GLOBALS_H

#include "game/ref.h"

typedef struct NameEntry NameEntry;

#ifdef __cplusplus
extern "C" {
#endif
extern REF(NameEntry) g_NameEntry;
extern REF(char) g_NameEntryBlankName;
extern const char g_NameEntryScrollBarPos[];
extern char NameEntry_vtable[];
#ifdef __cplusplus
}
#endif

#endif
