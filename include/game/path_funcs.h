#ifndef GAME_PATH_FUNCS_H
#define GAME_PATH_FUNCS_H

#ifdef __cplusplus
extern "C" {
#endif
char *Path_GetDir(const char *src, char *dst);
char *Path_GetExt(const char *path);
char *Path_GetFileName(const char *src, char *dst);
char *Path_StripExt(const char *src, char *dst);
#ifdef __cplusplus
}
#endif

#endif
