extern "C" unsigned int strlen(const char *);
extern "C" char *strcpy(char *, const char *);

extern "C" char *Path_GetDir(const char *p, char *d)
{
    int n = strlen(p);
    int i;
    strcpy(d, p);
    for (i = n - 1; i >= 0; i--) {
        char c = *(const char *)((int)p + i);
        if (c == 0x5C || c == 0x2F) {
            d[i] = 0;
            break;
        }
    }
    return d;
}
