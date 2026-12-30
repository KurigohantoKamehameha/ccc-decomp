#ifndef GAME_NAME_ENTRY_RES_FUNCS_H
#define GAME_NAME_ENTRY_RES_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void NameEntryRes_Clear(void *resArg);
void *NameEntryRes_Ctor(void *p);
void NameEntryRes_Dtor(void *self, int flags);
void NameEntryRes_Release(void *unused);
#ifdef __cplusplus
}
#endif

#endif
