#ifndef GAME_PATH_FUNCS_H
#define GAME_PATH_FUNCS_H

extern "C" {
char *Path_GetDir(const char *p, char *d);
char *Path_GetExt(const char *s);
char *Path_GetFileName(const char *p, char *d);
char *Path_StripExt(const char *s, char *d);
}

#endif
