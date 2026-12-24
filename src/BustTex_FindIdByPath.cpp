struct N {
    int id;
    const char *name;
    int x;
};

extern "C" N g_BustNames[1];
extern "C" void memset(void *, int, int);
extern "C" void Path_StripExt(const char *, char *);
extern "C" void Path_GetFileName(char *, char *);
extern "C" int strcmp(const char *, const char *);

extern "C" int BustTex_FindIdByPath(const char *s)
{
    char b[0x100];
    int r = -1;
    memset(b, 0, 0xFF);
    Path_StripExt(s, b);
    Path_GetFileName(b, b);
    for (unsigned i = 0; i < 0x6E; i++) {
        if (strcmp(b, g_BustNames[i].name) == 0) {
            r = g_BustNames[i].id;
            break;
        }
    }
    return r;
}
