#include "game/libc_funcs.h"
#include "game/portrait_funcs.h"

extern "C" {
typedef struct Entry
{
    int f0;
    void *context;
    const char *format;
} Entry;

extern Entry *Portrait_FindEx(int);
extern Entry *Portrait_Find(int);
extern char s_fmt_s[1];

int Portrait_Load(int id, void *data, int n, unsigned char alternate, unsigned char option)
{
    char path[128];
    Entry *entry;
    if (alternate)
        entry = Portrait_FindEx(id);
    else
        entry = Portrait_Find(id);
    if (entry) {
        void *context;
        memset(path, 0, 128);
        const char *format = entry->format;
        if (n < 0) {
            sprintf(path, s_fmt_s, format);
            context = entry->context;
        } else {
            sprintf(path, format, n);
            context = entry->context;
        }
        Portrait_LoadTexture((int)context, (int)path, (int)data, option);
        return 1;
    }
    return 0;
}
}
