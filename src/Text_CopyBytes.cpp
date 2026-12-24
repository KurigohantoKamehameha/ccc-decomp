#include "game/text_funcs.h"

void Text_CopyBytes(char *d, const char *s, int n)
{
    int i;
    for (i = 0; i < n; i++) {
        *d = *s;
        d++;
        s++;
    }
}
