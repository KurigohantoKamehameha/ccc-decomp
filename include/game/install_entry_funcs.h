#ifndef GAME_INSTALL_ENTRY_FUNCS_H
#define GAME_INSTALL_ENTRY_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void *InstallEntry_Ctor(void *entry, char *name, unsigned char flag);
void InstallEntry_Dtor(void *entry, int flag);
#ifdef __cplusplus
}
#endif

#endif
