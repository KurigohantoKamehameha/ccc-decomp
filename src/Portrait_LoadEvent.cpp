extern "C" {
typedef struct Entry
{
    int f0;
    void *context;
    const char *format;
} Entry;

extern Entry *Portrait_FindEvent(int);
extern const char s_fmt_s[1];
extern void *memset(void *, int, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void Portrait_LoadTexture(void *, char *, void *, void *);

int Portrait_LoadEvent(int id, void *data, int n)
{
    char path[128];
    Entry *entry = Portrait_FindEvent(id);
    if (!entry)
        goto failure;
    memset(path, 0, sizeof(path));
    if (n < 0)
        sprintf(path, s_fmt_s, entry->format);
    else
        sprintf(path, entry->format, n);
    Portrait_LoadTexture(entry->context, path, data, 0);
    return 1;
failure:
    return 0;
}
}
