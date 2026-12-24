extern "C" {
typedef struct Obj {
    char pad0[0x1C0];
    char name[1];
} Obj;

extern char D_08A1FE58[1];
extern char D_08A1FE5C[1];
extern char D_08A1FE60[1];
extern char D_08A1FE64[1];
int strlen(const char *s);
char *strstr(const char *s, const char *t);

unsigned char Field_IsServantName(void *oArg)
{
    Obj *o = (Obj *)oArg;
    char *s = o->name;
    int r;
    if (strlen(s) == 0)
        return 0;
    r = 0;
    if (strstr(s, D_08A1FE58) != 0 || strstr(s, D_08A1FE5C) != 0 || strstr(s, D_08A1FE60) != 0 ||
        strstr(s, D_08A1FE64) != 0)
        r = 1;
    return r;
}
}
