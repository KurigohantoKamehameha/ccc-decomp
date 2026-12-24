extern const char D_08A21C2C[];
extern int func_08984A78(int, const char *, int);
extern int func_08976300(void);
extern int func_089700CC(void);

int func_089700F4(int *size, int full)
{
    int extra = 0;
    if (size == 0) {
        func_08984A78(0, D_08A21C2C, -2);
        return -2;
    }
    if (func_08976300() == 0 || full != 0)
        extra = func_089700CC();
    *size = extra + 0x338;
    return 0;
}
