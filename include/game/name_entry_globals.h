#ifndef GAME_NAME_ENTRY_GLOBALS_H
#define GAME_NAME_ENTRY_GLOBALS_H

typedef struct NameEntry NameEntry;

#ifdef __cplusplus
extern "C" {
#endif
extern NameEntry *g_NameEntry;
extern char *g_NameEntryBlankName;
extern const char g_NameEntryScrollBarPos[];
extern char NameEntry_vtable[];
#ifdef __cplusplus
}
#endif

#endif
