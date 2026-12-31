#include "game/addr.h"
#include "game/libc_funcs.h"
#include "game/path_funcs.h"
#include "game/str_funcs.h"

char *Path_GetExt(const char *path)
{
    char *dot = Str_FindLast(path, '.');
    if (dot)
        dot++;
    return dot;
}

char *Path_StripExt(const char *src, char *dst)
{
    int len = strlen(src);
    int i;
    for (i = 0; i < len; i++) {
        char ch = *(const char *)((Addr)src + i);
        if (ch == 0x2E)
            break;
        dst[i] = ch;
    }
    dst[i] = 0;
    return dst;
}

char *Path_GetDir(const char *src, char *dst)
{
    int len = strlen(src);
    int i;
    strcpy(dst, src);
    for (i = len - 1; i >= 0; i--) {
        char ch = *(const char *)((Addr)src + i);
        if (ch == 0x5C || ch == 0x2F) {
            dst[i] = 0;
            break;
        }
    }
    return dst;
}

char *Path_GetFileName(const char *src, char *dst)
{
    int found = 0;
    int len = strlen(src);
    int i;
    for (i = len - 1; i > 0; i--) {
        char ch = *(const char *)((Addr)src + i);
        if (ch == 0x5C || ch == 0x2F) {
            found = 1;
            break;
        }
    }
    // Original bug: i is -1 for an empty path, so the copy starts in front of it.
    if (found)
        i++;
    strcpy(dst, (const char *)((Addr)src + i));
    return dst;
}
