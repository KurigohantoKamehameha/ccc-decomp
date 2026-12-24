extern int func_08978C68(const char *, int *);
extern int func_08979C44(const char *, void *);

int func_08978D54(const char *path, int *exists)
{
    char stat[0x60];
    int device[4];
    int result;
    if (func_08978C68(path, device) != 0 || device[0] == -1) {
        *exists = 0;
        return -1;
    }
    result = func_08979C44(path, stat);
    if (result != 0) {
        *exists = 0;
        if (device[0] == 2)
            return result == 0x80010002 ? -11 : 0;
        return 0;
    }
    *exists = 1;
    return 0;
}
