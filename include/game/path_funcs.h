#ifndef GAME_PATH_FUNCS_H
#define GAME_PATH_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
char *Path_GetDir(const char *p, char *d);
char *Path_GetExt(const char *s);
char *Path_GetFileName(const char *p, char *d);
char *Path_StripExt(const char *s, char *d);
#ifdef __cplusplus
}
#endif

#endif
