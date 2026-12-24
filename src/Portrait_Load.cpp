extern "C" {
typedef struct Entry
{
    int f0;
    void *context;
    const char *format;
} Entry;

extern Entry *Portrait_FindEx(int), *Portrait_Find(int);
extern char s_fmt_s[1];
extern void *memset(void *, int, unsigned int);
extern int sprintf(char *, const char *, ...);
extern void Portrait_LoadTexture(void *, char *, void *, unsigned char);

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
        Portrait_LoadTexture(context, path, data, option);
        return 1;
    }
    return 0;
}
}
