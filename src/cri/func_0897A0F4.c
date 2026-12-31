#include "game/addr.h"

extern int strlen(const char *);

int func_0897A0F4(const char *path)
{
    int length = strlen(path);
    const char *end;
    int result = 0;
    signed char dot, e, d, a, t;
    if (length < 5)
        return 0;
    end = path + length;
    dot = end[-5];
    e = end[-4];
    d = end[-3];
    a = end[-2];
    t = end[-1];
    if (dot == '.' && (e == 'e' || e == 'E') && (d == 'd' || d == 'D') && (a == 'a' || a == 'A') && (t == 't' || t == 'T'))
        result = 1;
    return result;
}
