typedef struct {
    int f0;
    void *context;
    const char *format;
} Entry;
extern Entry *Portrait_FindEvent(int);
extern const char D_089AFB2C[1];
extern void *memset(void *, int, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void func_0881E514(void *, char *, void *, void *);
int Portrait_LoadEvent(int id, void *data, int n)
{
    char path[128];
    Entry *entry = Portrait_FindEvent(id);
    if (!entry)
        goto failure;
    memset(path, 0, sizeof(path));
    if (n < 0)
        sprintf(path, D_089AFB2C, entry->format);
    else
        sprintf(path, entry->format, n);
    func_0881E514(entry->context, path, data, 0);
    return 1;
failure:
    return 0;
}
