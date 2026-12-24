#ifndef GAME_STR_FUNCS_H
#define GAME_STR_FUNCS_H

extern "C" {
char *Str_FindLast(const char *s, char c);
char *Str_FindLastChar(const char *s, char c);
int Str_InList(const char *s, const char **tab, int n);
}

#endif
