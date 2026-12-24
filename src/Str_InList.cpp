#include "game/libc_funcs.h"
#include "game/str_funcs.h"

int Str_InList(const char *s, const char **tab, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        if (strcmp(s, tab[i]) == 0)
            return 1;
    }
    return 0;
}
