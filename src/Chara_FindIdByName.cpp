extern "C" {
extern int g_CharaNameCount;
extern char g_CharaNames[1][5];
extern int strcmp(const char *, const char *);

int Chara_FindIdByName(const char *name)
{
    int i = 0;
    if (i < g_CharaNameCount) {
        char (*current)[5] = g_CharaNames + i;
        do {
            if (strcmp(*current, name) == 0)
                return i;
            ++i;
            ++current;
        } while (i < g_CharaNameCount);
    }
    return -1;
}
}
