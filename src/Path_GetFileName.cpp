extern "C" unsigned int strlen(const char *);
extern "C" char *strcpy(char *, const char *);

extern "C" char *Path_GetFileName(const char *p, char *d)
{
    int found = 0;
    int n = strlen(p);
    int i;
    for (i = n - 1; i > 0; i--) {
        char c = *(const char *)((int)p + i);
        if (c == 0x5C || c == 0x2F) {
            found = 1;
            break;
        }
    }
    if (found)
        i++;
    strcpy(d, (const char *)((int)p + i));
    return d;
}
