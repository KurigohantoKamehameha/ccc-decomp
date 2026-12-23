extern int D_08A28350;
extern char D_08B64458[1][5];
extern int strcmp(const char *, const char *);
int Chara_FindIdByName(const char *name)
{
    int i = 0;
    if (i < D_08A28350) {
        char (*current)[5] = D_08B64458 + i;
        do {
            if (strcmp(*current, name) == 0)
                return i;
            ++i;
            ++current;
        } while (i < D_08A28350);
    }
    return -1;
}
