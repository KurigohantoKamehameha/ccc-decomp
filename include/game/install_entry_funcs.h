#ifndef GAME_INSTALL_ENTRY_FUNCS_H
#define GAME_INSTALL_ENTRY_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
void *InstallEntry_Ctor(void *param_1, char *param_2, unsigned char param_3);
void InstallEntry_Dtor(void *p, int flag);
#ifdef __cplusplus
}
#endif

#endif
